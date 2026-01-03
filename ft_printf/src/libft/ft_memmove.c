/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/06 16:51:49 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/20 10:14:14 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*new_dst;
	const unsigned char	*new_src;

	if (dest > src)
	{
		new_dst = (unsigned char *) dest + n;
		new_src = (const unsigned char *) src + n;
		while (n--)
			*(--new_dst) = *(--new_src);
	}
	else
		ft_memcpy(dest, src, n);
	return (dest);
}
