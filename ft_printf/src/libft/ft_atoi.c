/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: profchaos <profchaos@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:36:14 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/20 19:57:02 by profchaos        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isspace(unsigned char c)
{
	if (c == ' ' || (c >= 9 && c <= 13))
		return (1);
	return (0);
}

static int	tonum(char c)
{
	return ((int)(c - '0'));
}

int	ft_atoi(const char *nptr)
{
	int		signe;
	long	nb;

	signe = 1;
	nb = 0;
	while (ft_isspace((unsigned char)*nptr))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			signe = -1;
		nptr++;
	}
	while (*nptr && ft_isdigit((unsigned char)*nptr))
	{
		nb = nb * 10 + tonum(*nptr);
		nptr++;
	}
	return ((int)(signe * nb));
}
