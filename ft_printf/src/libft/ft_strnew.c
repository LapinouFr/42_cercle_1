/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: profchaos <profchaos@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/22 13:52:53 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/25 01:38:21 by profchaos        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnew(size_t len, char fill)
{
	char	*str;

	if (len == 0)
		return (ft_strdup(""));
	str = (char *)malloc((len + 1) * sizeof (char));
	if (!str)
		return (NULL);
	ft_memset(str, fill, len);
	str[len] = '\0';
	return (str);
}
