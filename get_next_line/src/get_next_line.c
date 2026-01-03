/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:24 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/16 20:09:11 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	refill_buffer(t_states *states, t_stash *stash)
{
	char	*new_buffer;
	int		rd_len;

	if (states->buffer_len - states->pos < BUFFER_SIZE)
	{
		states->buffer_len += states->min_len;
		new_buffer = (char *)malloc((states->buffer_len) * sizeof (char));
		if (!new_buffer)
			return (1);
		ft_memcpy(new_buffer, states->buffer, states->pos);
		clean_me(2, states, stash);
		states->buffer = new_buffer;
	}
	if (!states->buffer)
		return (1);
	rd_len = read(stash->fd, states->buffer + states->pos, BUFFER_SIZE);
	if (rd_len == 0 && states->pos > 0)
	{
		states->eol = 1;
		return (0);
	}
	if (rd_len <= 0)
		return (1);
	states->read_len += rd_len;
	return (0);
}

static void	build_me(t_states *states, t_stash *stash, int *ret_code)
{
	if (states->read_len - states->pos <= 0)
	{
		*ret_code = refill_buffer(states, stash);
		if (*ret_code != 0)
			return ;
	}
	while (states->eol == 0 && states->read_len - states->pos > 0)
	{
		if (states->buffer[states->pos] == '\n')
			states->eol = 1;
		states->pos++;
	}
	if (states->eol && states->read_len - states->pos > 0)
	{
		clean_me(1, states, stash);
		stash->len = states->read_len - states->pos;
		stash->buffer = (char *)malloc(stash->len * sizeof (char));
		if (!stash->buffer)
		{
			*ret_code = 1;
			return ;
		}
		ft_memcpy(stash->buffer, states->buffer + states->pos, stash->len);
	}
}

static int	pre_build_me(t_states *states, t_stash *stash)
{
	char	*new_buffer;
	int		ret_code;

	ret_code = 0;
	new_buffer = NULL;
	if (stash->len > 0)
	{
		new_buffer = (char *)malloc(states->min_len * sizeof (char));
		if (!new_buffer)
			return (1);
		states->buffer_len = states->min_len;
		states->buffer = new_buffer;
		ft_memcpy(states->buffer, stash->buffer, stash->len);
		states->pos = 0;
		states->read_len = stash->len;
		clean_me(1, states, stash);
	}
	while (!ret_code && states->eol == 0)
	{
		build_me(states, stash, &ret_code);
	}
	return (ret_code);
}

static char	*my_gnl(t_states *states, t_stash *stash)
{
	char	*ret;
	int		rcode;

	rcode = pre_build_me(states, stash);
	if (rcode)
		return (clean_me(0x7FFFFFFF, states, stash));
	ret = NULL;
	ret = (char *)malloc((states->pos + 1) * sizeof (char));
	if (!ret)
		return (clean_me(16 | 8 | 2 | 1, states, stash));
	ft_memcpy(ret, states->buffer, states->pos);
	ret[states->pos] = '\0';
	clean_me(rcode | 32 | 16 | 8 | 2, states, stash);
	return (ret);
}

char	*get_next_line(int fd)
{
	static t_stash	stash;
	t_states		states;

	if (stash.fd != fd)
		clean_me(1, &states, &stash);
	if (BUFFER_SIZE <= 0 || fd < 0)
		return (clean_me(1, &states, &stash));
	states.buffer = NULL;
	clean_me(32 | 16 | 8, &states, &stash);
	states.eol = 0;
	if (BUFFER_SIZE < STR_MIN_SIZE)
		states.min_len = STR_MIN_SIZE;
	else
		states.min_len = BUFFER_SIZE;
	stash.fd = fd;
	if (!stash.buffer)
		clean_me(1, &states, &stash);
	return (my_gnl(&states, &stash));
}
