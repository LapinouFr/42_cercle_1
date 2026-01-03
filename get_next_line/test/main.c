#include "../src/get_next_line.h"
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <fcntl.h>
#include <malloc.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat"
#pragma clang diagnostic ignored "-Wint-conversion"
#pragma clang diagnostic ignored "-Wmissing-variable-declarations"
#pragma clang diagnostic ignored "-Wnewline-eof"
#pragma clang diagnostic ignored "-Wreturn-type"
#pragma clang diagnostic ignored "-Wshadow"
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-function"

char RST[] = "\033[0m";
char BLD[] = "\033[1m";
char DIM[] = "\033[2m";
char ITA[] = "\033[3m";
char UNL[] = "\033[4m";
char INV[] = "\033[7m";
char HID[] = "\033[8m";
char STK[] = "\033[9m";

char BK[] = "\033[30m";
char RD[] = "\033[31m";
char GR[] = "\033[32m";
char YE[] = "\033[33m";
char BL[] = "\033[34m";
char MG[] = "\033[35m";
char TL[] = "\033[36m";
char WT[] = "\033[37m";

char LBK[] = "\033[90m"; //# Gris clair
char LRD[] = "\033[91m"; //# Rouge clair
char LGR[] = "\033[92m"; //# Vert clair
char LYE[] = "\033[93m"; //# Jaune clair
char LBL[] = "\033[94m"; //# Bleu clair
char LMG[] = "\033[95m"; //# Magenta clair
char LTL[] = "\033[96m"; //# Cyan clair
char LWT[] = "\033[97m"; //# Blanc brillant

char FBK[] = "\033[40m";
char FRD[] = "\033[41m";
char FGR[] = "\033[42m";
char FYE[] = "\033[43m";
char FBL[] = "\033[44m";
char FMG[] = "\033[45m";
char FTL[] = "\033[46m";
char FWT[] = "\033[47m";

int main(int ac, char **av)
{
	(void) ac;
	(void) av;
	int	fd;
	char *ptr;
	char filename[256];


	printf("@@@[   main   ]@@@  \n\n");
	int file = 1;
	while (1)
	{
		sprintf(filename, "testfiles/fichier_%04d.txt", file);
		fd = open(filename, O_RDONLY);
		if (fd < 0)
			break ;
		printf("\n\nx_x Fichier testfiles\033[1m\033[33m\033[7m/fichier_%04d.txt\033[0m\n\n", file);
		int i = 1;
		while (1)
		{
			ptr = get_next_line(fd);
			//printf("\n\n@@@[   main debug  (start)  ]@@@\n");
			if (ptr)
				printf("> \033[1m\033[35m\033[7mLigne % 4d : %s\033[0m", i, ptr);
			else
				printf("> \033[1m\033[36m\033[7m%s\033[0m", ptr);
			//printf("\n@@@[   main debug  (stop)  ]@@@\n\n");


			free(ptr);

			if (!ptr)
				break ;
			i++;
			// if (i == 3)
			// 	break ;
		}
		close(fd);
		file++;
	}




}

#pragma clang diagnostic push
