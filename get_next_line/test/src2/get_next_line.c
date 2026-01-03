/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:44:24 by smaitre           #+#    #+#             */
/*   Updated: 2024/12/16 17:59:14 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
//#include "../test/main.h"

/**
 * stash clean			: 1
 * states clean			: 2
 * fail					: 4
 * states full clean	: 58
 * full clean			: 59
 */
static void	*clean_me(int rcode, t_states *mystates, t_stash *stash)
{

	if ((rcode & 2) == 2)
	{
		//debug("@@@[   gnl   ]@@@  ~~~ clean buffer\n");
		if (mystates->buffer)
			free(mystates->buffer);
		mystates->buffer = NULL;
	}
	if ((rcode & 8) == 8)
		mystates->buffer_len = 0;
	if ((rcode & 16) == 16)
		mystates->pos = 0;
	if ((rcode & 32) == 32)
		mystates->read_len = 0;
	if ((rcode & 1) == 1)
	{
		//debug("@@@[   gnl   ]@@@  ~~~ clean stash\n");
		if (stash->buffer)
			free(stash->buffer);
		stash->buffer = NULL;
		stash->len = 0;
	}
	//debug("\033[31m\033[1moxxxxx|==(rcode)==> %d\033[0m\n", rcode);
	return (NULL);
}

static int	refill_buffer(t_states *mystates, t_stash *stash)
{
	char	*new_buffer;
	int		rd_len;
		//==== Si la longueur disponible est plus petite  que le read BUFFER ===//
		if (mystates->buffer_len - mystates->pos < BUFFER_SIZE)
		{
			// ============= Si le buffer courant n'est pas defini ============
			//debug("@@@[   get_next_part   ]@@@  ~~~ new buffer\n");
			//debug("oxxxxx|===========> %ld\n", mystates->malloc_min_size);
			new_buffer = (char *)malloc((mystates->buffer_len + mystates->min_len) * sizeof (char));
			if (!new_buffer)
				return (4);
			
			//debug("@@@[   get_next_part   ]@@@  ~~~ cpy buffer\n");
			ft_memcpy(new_buffer, mystates->buffer, mystates->pos);
			clean_me(2, mystates, stash);

			//debug("@@@[   get_next_part   ]@@@  ~~~ redef buffer\n");
			mystates->buffer_len += mystates->min_len;
			mystates->buffer = new_buffer;
		}
		if (!mystates->buffer)
			return (4);
		//============= LECTURE ============//
		//debug("@@@[   get_next_part   ]@@@  ~~~ read (%d)\n", BUFFER_SIZE);
		rd_len = read(stash->fd, mystates->buffer + mystates->pos, BUFFER_SIZE);
		//debug("oxxxxx|====(imm rd_len)====> %d\n", rd_len);
		//================== Arret de lecture premature EOF ================//
		if (rd_len == 0 && mystates->pos > 0)
			return (1);
		//================ Rien a lire ou ERROR =====================//
		if (rd_len <= 0)
			return (4);
		mystates->read_len += rd_len;	
	return (0);
}
static int	pre_build_me(t_states *mystates, t_stash *stash)
{
	char	*new_buffer;
	int		new_line;
	int		ret;

	new_buffer = NULL;
	//debug("\n\n==================@@@[   get_next_part   ]@@@==================\n\n");
	// ================ Si une remise est trouvee ===============//
	if (stash->len > 0)
	{
		//debug("@@@[   get_next_part   ]@@@  ~~~ stash found\n");
		//my_clean(2, mystates, stash);
		//my_clean(26, mystates, stash);
		new_buffer = (char *)malloc(mystates->min_len * sizeof (char));
		if (!new_buffer)
			return (4);
		mystates->buffer_len = mystates->min_len;
		mystates->buffer = new_buffer;
		ft_memcpy(mystates->buffer, stash->buffer, stash->len);
		mystates->pos = 0;
		mystates->read_len = stash->len;
		// =============== Reset de la remise ==============//
		clean_me(1, mystates, stash);
	}


	new_line = 0;
	//=============== Tant qu'on a pas atteint la fin de ligne ===============//
	while (new_line == 0)
	{

		if (mystates->read_len - mystates->pos <= 0)
		{
			ret = refill_buffer(mystates, stash);
			if (ret != 0)
				return (ret);
			continue ;
		}
		while (new_line == 0 && mystates->read_len - mystates->pos > 0)
		{
			//============== Recherche du \n ================//
			if (mystates->buffer[mystates->pos] == '\n')
				new_line = 1 ;
			mystates->pos++;
		}
		//debug("@@@[   get_next_part   ]@@@  ~~~ new_line found\n");
		//debug("oxxxxx|===========> %s\n", new_line ? "Yes" : "No...");
		//mystates->current_pos += i;


		//debug("@@@[   get_next_part   ]@@@  ~~~ need stash\n");

		//================== Remise du reste des donnees lues ==================//
		if (new_line && mystates->read_len - mystates->pos > 0)
		{
			//mystates->current_pos++;
			//======== Calcul de la longueur de la remise ===========//
			// debug("@@@[   get_next_part   ]@@@  ~~~ create stash\n");
			clean_me(1, mystates, stash);
			stash->len = mystates->read_len - mystates->pos;
			//stash->len = BUFFER_SIZE - new_line;
			stash->buffer = (char *)malloc(stash->len * sizeof (char));
			if (!stash->buffer)
				return (4);
			//mystates->current_pos += new_line;
			// debug("oxxxxx|======(stash len)======> %zd\n", stash->len);
			//debug("@@@[   get_next_part   ]@@@  ~~~ memcpy stash\n");
			// debug("oxxxxx|===(pos)===> %zd\n", mystates->current_pos);
			ft_memcpy(stash->buffer, mystates->buffer + mystates->pos, stash->len);
			//debug("@@@[   get_next_part   ]@@@  ~~~ memcpy new_line\n");
		}
		//else
			//mystates->current_pos += i;

		// int rd_len = mystates->read_len - mystates->current_pos;
		// debug("oxxxxx|======(rd_len)======> %d\n", rd_len);
		// debug("oxxxxx|====(buffer_len)====> %ld\n", mystates->buffer_len);
		// debug("oxxxxx|=====(read_len)=====> %ld\n", mystates->read_len);
		// debug("oxxxxx|========(pos)=======> %ld\n", mystates->current_pos);

		// debug2((mystates->current_pos - rd_len), "@@@>>> buffers >>>\n\033[1m\033[34m\033[7m%s\033[0m", (char *)(mystates->buffer));
		// debug2((rd_len), "\033[1m\033[32m\033[7m%s\033[0m", (char *)(mystates->buffer + mystates->current_pos - rd_len));
		// debug2((mystates->buffer_len - mystates->current_pos), "\033[1m\033[31m\033[7m%s\033[0m\n", (char *)(mystates->buffer + mystates->current_pos));
		// if (stash->len>0)
		// 	debug2((stash->len), "\033[1m\033[30m\033[7m%s\033[0m\n", stash->buffer);
	}
	return (0);
}


static char	*my_gnl(t_states *mystates, t_stash *stash)
{
	char	*ret;
	int	rcode;

	rcode = pre_build_me(mystates, stash);
	if ((rcode & 4) == 4)
		return (clean_me(rcode | 59, mystates, stash));
	ret = NULL;
	//debug("@@@[   gnl   ]@@@  ~~~ retour normal\n");
	//debug("@@@[   gnl   ]@@@  ~~~ creation buf retour\n");
	//debug("oxxxxx|===========> %ld\n", mystates->current_pos + 1);
	ret = (char *)malloc((mystates->pos + 1) * sizeof (char));
	if (!ret)
		return (clean_me(27, mystates, stash));
	//debug("@@@[   gnl   ]@@@  ~~~ memcpy buf retour\n");
	ft_memcpy(ret, mystates->buffer, mystates->pos);
	ret[mystates->pos] = '\0';
	clean_me(rcode | 58, mystates, stash);
	return (ret);
}

char	*get_next_line(int fd)
{
	static t_stash	stash;
	t_states	mystates;

	if (stash.fd != fd)
		clean_me(1, &mystates, &stash);
	if (BUFFER_SIZE <= 0 || fd < 0)
		return (clean_me(1, &mystates, &stash));
	mystates.buffer = NULL;
	clean_me(56, &mystates, &stash);
	if (BUFFER_SIZE < STR_MIN_SIZE)
		mystates.min_len = STR_MIN_SIZE;
	else
		mystates.min_len = BUFFER_SIZE;
	stash.fd = fd;
	if (!stash.buffer)
		clean_me(1, &mystates, &stash);
	return (my_gnl(&mystates, &stash));
}
