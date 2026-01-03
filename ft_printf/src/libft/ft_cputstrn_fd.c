/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cputstrn_fd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 18:37:31 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/27 14:17:48 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

ssize_t	ft_cputstrn_fd(char *s, size_t n, int fd)
{
	ssize_t	len;
	ssize_t	clen;
	size_t	i;

	len = 0;
	i = 0;
	if (!s)
		return (0);
	while (i < n)
	{
		clen = ft_cputchar_fd(s[i], fd);
		if (clen > 0)
			len++;
		i++;
	}
	return (len);
}
