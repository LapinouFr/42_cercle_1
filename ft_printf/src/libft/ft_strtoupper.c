/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtoupper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 12:17:35 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/27 13:06:19 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_toupper_wrapper(unsigned int index, char *s)
{
	(void) index;
	*s = (char)ft_toupper(*s);
	return ;
}

void	ft_strtoupper(char *str)
{
	ft_striteri(str, &ft_toupper_wrapper);
}
