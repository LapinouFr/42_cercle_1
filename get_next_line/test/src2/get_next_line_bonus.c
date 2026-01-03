/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:24 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/12 17:00:02 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	process_next(t_states *st, t_stash *rs)
{
	if (st->read_size == -1)
	{
		st->ret_str = srealloc(st->ret_str, NULL, 0, 0);
		rs->buffer = srealloc(rs->buffer, NULL, 0, 0);
		return (1);
	}
	if (st->read_size == 0)
	{
		if (rs->buffer && rs->len > 0)
			st->ret_str = srealloc(st->ret_str, rs->buffer, 0, rs->len);
		else
			st->ret_str = srealloc(st->ret_str, NULL, 0, 0);
		rs->buffer = srealloc(rs->buffer, NULL, 0, 0);
		return (1);
	}
	if (st->read_bfr)
	{
		rs->buffer = srealloc(rs->buffer, st->read_bfr, rs->len, st->read_size);
		rs->len += st->read_size;
	}
	return (0);
}

static void	get_next_part(t_states *st, t_stash *rs)
{
	size_t	i;

	while (1)
	{
		if (rs->buffer && rs->len > 0)
		{
			i = 0;
			while (i < rs->len)
			{
				if (rs->buffer[i++] == '\n')
				{
					st->ret_str = srealloc(st->ret_str, rs->buffer, 0, i);
					rs->len = rs->len - i;
					rs->buffer = srealloc(rs->buffer, rs->buffer + i, 0, rs->len);
					return ;
				}
			}
		}
		st->read_size = read(rs->fd, st->read_bfr, BUFFER_SIZE);
		if (process_next(st, rs))
			return ;
	}
}

char	*get_next_line(int fd)
{
	t_states		st;
	static t_stash	*rests;
	t_stash			*rest;

	rest = get_sfd(&rests, fd);
	if (BUFFER_SIZE <= 0 || fd < 0 || !rest)
		return (remove_sfd(&rests, fd));
	st.read_bfr = (char *)malloc(BUFFER_SIZE * sizeof(char));
	if (!st.read_bfr)
		return (remove_sfd(&rests, fd));
	st.ret_str = NULL;
	st.str_len = 0;
	st.trunc = -1;
	st.read_size = -2;
	get_next_part(&st, rest);
	free(st.read_bfr);
	if (!rest->buffer)
		remove_sfd(&rests, fd);
	return (st.ret_str);
}
