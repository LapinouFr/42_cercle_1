# Supprime les messages "on entre dans..." et "on quitte..."
MAKEFLAGS += --no-print-directory

# Variables
FILES = \
	ft_max.c ft_min.c \
	ft_atoi.c ft_itoa.c ft_ltoa.c ft_utoa_base.c \
	ft_bzero.c ft_calloc.c ft_strdup.c \
	ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c \
	ft_memchr.c ft_memcmp.c ft_memcpy.c ft_memmove.c ft_memset.c \
	ft_cputnchar_fd.c ft_cputstrn_fd.c ft_cputchar_fd.c \
	ft_putchar_fd.c ft_putstr_fd.c \
	ft_putendl_fd.c ft_putnbr_fd.c ft_putunbr_fd.c \
	ft_strjoin.c ft_split.c ft_substr.c \
	ft_striteri.c ft_strmapi.c \
	ft_strlcat.c ft_strlcpy.c \
	ft_strnew.c \
	ft_strrchr.c ft_strchr.c ft_strnstr.c ft_strncmp.c \
	ft_strlen.c ft_unblen.c ft_nblen.c \
	ft_strtrim.c \
	ft_tolower.c ft_toupper.c ft_strtolower.c ft_strtoupper.c \
	ft_lstsize.c ft_lstnew.c ft_lstlast.c \
	ft_lstadd_back.c ft_lstadd_front.c \
	ft_lstclear.c ft_lstdelone.c \
	ft_lstmap.c ft_lstiter.c \

HEADERS = libft.h
SRC = .
INC = .
NAME = libft.a
RECOMPILED_COUNT = 0

# Commandes
CC 				:= clang
CFLAGS			:= -Wall -Wextra -Werror
AR 				:= ar -rc
RL				:= ranlib

ifneq (,$(filter debug,$(MAKECMDGOALS)))
	CFLAGS 	+= -pedantic -g3 -O0 -fdiagnostics-color=always -fno-omit-frame-pointer -fsanitize-recover \
				-Wshadow -fstack-protector-strong -fsanitize=alignment,pointer-overflow
	ifneq (,$(filter a1,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=address,undefined,leak,bounds
	endif
	ifneq (,$(filter a2,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=signed-integer-overflow -Weverything
	endif
	ifneq (,$(filter m1,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=undefined,memory,bounds
	endif
	ifneq (,$(filter m2,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=signed-integer-overflow -Weverything
	endif	
	ifneq (,$(filter t,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=thread,signed-integer-overflow,undefined,leak,bounds -Weverything
	endif
	ifneq (,$(filter asm,$(MAKECMDGOALS)))
		CFLAGS += -masm=intel
	endif
endif

RST = \033[0m
BLD = \033[1m
DIM = \033[2m
ITA = \033[3m
UNL = \033[4m
INV = \033[7m
HID = \033[8m
STK = \033[9m

BK = \033[30m
RD = \033[31m
GR = \033[32m
YE = \033[33m
BL = \033[34m
MG = \033[35m
TL = \033[36m
WT = \033[37m

LBK = \033[90m # Gris clair
LRD = \033[91m # Rouge clair
LGR = \033[92m # Vert clair
LYE = \033[93m # Jaune clair
LBL = \033[94m # Bleu clair
LMG = \033[95m # Magenta clair
LTL = \033[96m # Cyan clair
LWT = \033[97m # Blanc brillant

FBK = \033[40m
FRD = \033[41m
FGR = \033[42m
FYE = \033[43m
FBL = \033[44m
FMG = \033[45m
FTL = \033[46m
FWT = \033[47m

OK = $(GR)[🐈]$(RST)
KO = $(RD)[KO]$(RST)

LIBN = $(TL)libft$(RST)
LIBNTL = $(FTL)$(WT)libft$(RST)
LIBNRD = $(FRD)$(WT)libft$(RST)


RMOBJ = rm -f $(OBJS) *.s
RMLIB = rm -f $(NAME)

# substituer UNIQUEMENT dans la liste FILES les noms *.c en ./srcs/*.o
OBJS = $(patsubst %.c, $(SRC)/%.o, $(FILES))



# Regle par défaut : compilation standard
all: .disp $(NAME)

debug: 
	@$(MAKE) fclean
	@norminette | grep -E 'Error!|Error:' | { \
		found=0; \
		while read -r line; do \
			found=1; \
			if echo "$$line" | grep -q "Error!"; then \
				echo "$(FRD)$(WT)$$(echo "$$line" | sed 's/: Error!//')$(RST)"; \
			else \
				echo "$(BLD)$(YE)$$(echo "$$line" | sed 's/Error: //')$(RST)"; \
			fi; \
		done; \
		if [ $$found -eq 0 ]; then \
			echo "$(OK) $(LIBN) : Norminette"; \
		fi; \
	}
	@$(MAKE) $(NAME)
	@echo "\n$(LIBN) : Flags de compilations : \n$(CFLAGS)"

.PHONY: a1 a2 m1 m2 t
a1 a2 m1 m2 t: debug
	@echo "\n===================== [$(LIBN) : Fin] =====================\n"

.disp:
	@if [ -f $(NAME) ]; then \
		echo "$(OK) $(LIBNTL) : La librairie est à jour."; \
	else \
		echo "$(BL)>>>>$(RST) $(LIBNTL) : Creation de la librairie..."; \
	fi

# Regle principale pour créer la bibliotheque avec les fichiers standard
$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBNTL) : Archivage" || \
		echo "$(KO) $(LIBNRD) : Erreur d'archivage"
	@$(RL) $(NAME) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBNTL) : Ranlib" || \
		echo "$(KO) $(LIBNRD) : Ranlib"

# Regle statique pour ne compiler uniquement le contenu de la liste
$(SRC)/%.o: $(SRC)/%.c $(INC)/$(HEADERS)
	@$(CC) $(CFLAGS) -I$(INC) -c $< -o $@ 1> /dev/null

clean:
	@$(RMOBJ) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBNTL) : Suppression des fichiers objets." || \
		echo "$(KO) $(LIBNRD) : Suppression des fichiers objets."

asm: $(OBJS)
	@$(foreach file, $(FILES), \
		$(CC) $(CFLAGS) -S -masm=intel -fverbose-asm $(SRC)/$(file) -o $(SRC)/$(file:.c=.s) && \
		echo "$(OK) $(LIBN) $(file:.c=.s) asm généré." || \
		echo "$(KO) $(LIBN) $(file:.c=.s) erreur asm.";)

fclean: clean
	@$(RMLIB) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBNTL) : Suppression de l'archive." || \
		echo "$(KO) $(LIBNRD) : Suppression de l'archive."

re: fclean
	$(MAKE) all

.PHONY: clean fclean re debug bonus