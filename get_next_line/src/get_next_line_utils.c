/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:29 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/16 17:59:14 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*clean_me(int rcode, t_states *mystates, t_stash *stash)
{
	if ((rcode & 2) == 2)
	{
		if (mystates->buffer)
			free(mystates->buffer);
		mystates->buffer = NULL;
	}
	if ((rcode & 8) == 8)
		mystates->buffer_len = 0;
	if ((rcode & 16) == 16)
		mystates->pos = 0;
	if ((rcode & 32) == 32)
		mystates->read_len = 0;
	if ((rcode & 1) == 1)
	{
		if (stash->buffer)
			free(stash->buffer);
		stash->buffer = NULL;
		stash->len = 0;
	}
	return (NULL);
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
