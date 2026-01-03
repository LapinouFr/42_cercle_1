/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:18 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/12 17:00:02 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 512
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stash
{
	int				fd;
	size_t			len;
	char			*buffer;
	struct s_stash	*next;
}	t_stash;

typedef struct s_states
{
	size_t	str_len;
	char	*read_bfr;
	char	*ret_str;
	ssize_t	read_size;
	ssize_t	trunc;	
}	t_states;

char	*get_next_line(int fd);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*srealloc(char *str, char *str_add, ssize_t old_sz, ssize_t sz_add);
t_stash	*get_sfd(t_stash **rests, int fd);
void	*remove_sfd(t_stash **rests, int fd);

#endif
