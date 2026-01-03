/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 19:37:31 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/20 10:31:48 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*new_s1;
	const unsigned char	*new_s2;
	size_t				i;

	new_s1 = (const unsigned char *)s1;
	new_s2 = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (new_s1[i] != new_s2[i])
			return ((int)(new_s1[i] - new_s2[i]));
		i++;
	}
	return (0);
}
