/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 12:29:59 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/20 10:08:11 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int		nb;
	t_list	*tmp;

	tmp = lst;
	nb = 0;
	while (tmp)
	{
		nb++;
		tmp = tmp->next;
	}
	return (nb);
}
