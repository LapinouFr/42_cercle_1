/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 18:05:58 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/20 10:20:52 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	const char	*new_s;

	new_s = (const char *)s + ft_strlen(s);
	while (new_s >= s)
	{
		if (*new_s == (char)c)
			return ((char *)(unsigned long long)new_s);
		new_s--;
	}
	return (NULL);
}
