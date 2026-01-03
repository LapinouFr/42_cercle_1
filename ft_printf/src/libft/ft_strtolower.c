/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtolower.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 12:24:45 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/27 13:06:56 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_tolower_wrapper(unsigned int index, char *s)
{
	(void) index;
	*s = (char)ft_tolower(*s);
	return ;
}

void	ft_strtolower(char *str)
{
	ft_striteri(str, &ft_tolower_wrapper);
}
