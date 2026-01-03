/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_nblen.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 15:15:50 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/27 15:16:15 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_nblen(long long int nb, size_t base_len)
{
	if (nb == 0)
		return (1);
	if (nb < 0)
		return (ft_unblen(-1 * nb, base_len) + 1);
	return (ft_unblen(nb, base_len));
}
