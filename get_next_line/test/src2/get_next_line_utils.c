/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:29 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/12 15:08:21 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	srealloc(char **str, char *str_add, ssize_t old_sz, ssize_t sz_add)
{
	char	*new_str;

	new_str = NULL;
	if (!(old_sz == 0 && sz_add == 0))
		new_str = (char *)malloc((old_sz + sz_add + 1) * sizeof(char));
	if (new_str)
	{
		if (*str)
			ft_memcpy(new_str, *str, old_sz);
		if (str_add)
			ft_memcpy(new_str + old_sz, str_add, sz_add);
		new_str[old_sz + sz_add] = '\0';
	}
	else
		new_str = NULL;
	if (*str)
		free(*str);
	*str = new_str;
	return (!new_str);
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
