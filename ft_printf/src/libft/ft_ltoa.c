/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ltoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 10:59:46 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/22 17:00:24 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_ltoa(long n)
{
	char	*s;
	size_t	len;
	int		sgn;

	sgn = 1;
	len = ft_nblen((size_t)n, 10);
	s = (char *)malloc((len + 1) * sizeof (char));
	if (!s)
		return (NULL);
	if (n < 0)
	{
		s[0] = '-';
		sgn = -1;
	}
	s[len] = '\0';
	if (n == 0)
		s[len - 1] = '0';
	while (n != 0)
	{
		s[len - 1] = (char)(sgn * (n % 10)) + '0';
		len--;
		n = n / 10;
	}
	return (s);
}
