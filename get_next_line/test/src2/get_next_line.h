/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:18 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/16 17:59:14 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 512
# endif

# include <stdlib.h>
# include <unistd.h>

# define STR_MIN_SIZE 200

char	*get_next_line(int fd);
void	*ft_memcpy(void *dest, const void *src, size_t n);
int		srealloc(char **str, char *str_add, ssize_t old_sz, ssize_t sz_add);

typedef struct s_stash
{
	int		fd;
	ssize_t	len;
	char	*buffer;
}	t_stash;

typedef struct new_states
{
	size_t	buffer_len;
	size_t	read_len;
	size_t	pos;
	size_t	min_len;
	char	*buffer;
}	t_states;

#endif
