/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:29 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/12 17:00:02 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

t_stash	*get_sfd(t_stash **rests, int fd)
{
	t_stash	*rest;
	t_stash	*tmp;
	
	tmp = *rests;
	rest = NULL;
	if (read(fd, 0, 0) < 0)
		return (NULL);
	while (tmp)
	{
		if (tmp->fd == fd)
			return (tmp);
		tmp = tmp->next;
	}
	rest = (t_stash *)malloc(1 * sizeof(t_stash));
	if (!rest)
		return (NULL);
	rest->next = *rests;
	rest->fd = fd;
	rest->buffer = NULL;
	rest->len = 0;
	*rests = rest;
	return (rest);
}

void	*remove_sfd(t_stash **rests, int fd)
{
	t_stash	*rest;
	t_stash	*prev;

	rest = *rests;
	prev = NULL;
	while (rest)
	{
		if (rest->fd == fd)
		{
			if (prev == NULL)
				*rests = rest->next;
			else
				prev->next = rest->next;
			free(rest);
			return (NULL);
		}
		prev = rest;
		rest = rest->next;
	}
	return (NULL);
}

char	*srealloc(char *str, char *str_add, ssize_t old_sz, ssize_t sz_add)
{
	char	*new_str;

	new_str = NULL;
	if (!(old_sz == 0 && sz_add == 0))
		new_str = (char *)malloc((old_sz + sz_add + 1) * sizeof(char));
	if (new_str)
	{
		if (str)
			ft_memcpy(new_str, str, old_sz);
		if (str_add)
			ft_memcpy(new_str + old_sz, str_add, sz_add);
		new_str[old_sz + sz_add] = '\0';
	}
	if (str)
		free(str);
	return (new_str);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char	*new_dst;
	unsigned char	*new_src;

	if (src == NULL && dest == NULL)
		return (NULL);
	if (n == 0)
		return (dest);
	new_dst = (unsigned char *)dest;
	new_src = (unsigned char *)src;
	while (n--)
		*(new_dst++) = *(new_src++);
	return (dest);
}
