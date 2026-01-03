# Supprime les messages "on entre dans..." et "on quitte..."
MAKEFLAGS += --no-print-directory


HEADERS		= ft_printf.h
SRCS		= ft_printf.c \
					ft_printf_process_nbr.c \
					ft_printf_process_str.c \
					ft_printf_process_hex.c \
					ft_printf_setparams.c


NAME 			= libftprintf.a
LIBFT_DIRNAME 	= libft

LIBFT_PATH 		:= $(LIBFT_DIRNAME)/libft.a
SRC_PATH 		:= .

CC 				= clang
CFLAGS 			= -Wall -Wextra -Werror

AR 				= ar -rc
RL				= ranlib
RM_OBJS 		= rm -f *.o *.s
RM_LIB 			:= rm -f $(NAME)

OBJS 		:= $(patsubst %.c, $(SRC_PATH)/%.o, $(SRCS))


ifneq (,$(filter debug,$(MAKECMDGOALS)))
	CFLAGS 	+= -pedantic -g3 -O0 -fdiagnostics-color=always -fno-omit-frame-pointer -fsanitize-recover \
			-Wshadow -fstack-protector-strong -fsanitize=alignment,pointer-overflow
	DMAKE	:= -j debug
	ifneq (,$(filter a1,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=address,undefined,leak,bounds
		DMAKE 	+= a1
	endif
	ifneq (,$(filter a2,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=signed-integer-overflow -Weverything
		DMAKE 	+= a2
	endif
	ifneq (,$(filter m1,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=undefined,memory,bounds
		DMAKE 	+= m1
	endif
	ifneq (,$(filter m2,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=signed-integer-overflow -Weverything
		DMAKE 	+= m2
	endif	
	ifneq (,$(filter t,$(MAKECMDGOALS)))
		CFLAGS 	+= -fsanitize=thread,signed-integer-overflow,undefined,leak,bounds -Weverything
		DMAKE 	+= t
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

OK = $(GR)[OK]$(RST)
KO = $(RD)[KO]$(RST)
LIBN = $(FBL)$(WT)libftprintf$(RST)
LIBN2 = $(FMG)$(WT)libftprintf$(RST)
LIBN3 = $(FGR)$(WT)libftprintf$(RST)
LIBN4 = $(FRD)$(WT)libftprintf$(RST)

all: $(NAME)
	
bonus: all

.PHONY: debug

debug:
	@$(MAKE) .pfclean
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
	@$(MAKE) -C $(LIBFT_DIRNAME) $(DMAKE)
	@cp $(LIBFT_PATH) $(NAME)
	@$(MAKE) $(LIBFT_PATH)
	@$(MAKE) all
	@echo "\n$(LIBN) : Flags de compilations : \n$(CFLAGS)"

.PHONY: a1 a2 m1 m2 t
a1 a2 m1 m2 t: debug
	@echo "\n\n===================== [$(TL)libftprintf$(RST) : Fin] =====================\n"	

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@ 1> /dev/null && \
		echo "\$(OK) $(LIBN) : Compilation de $<" 

$(LIBFT_PATH):
	@$(MAKE) -C $(LIBFT_DIRNAME) $(DMAKE)
	@cp $(LIBFT_PATH) $(NAME)

$(NAME): $(LIBFT_PATH) $(OBJS)
	@$(AR) $(NAME) $(OBJS) > /dev/null 2>&1 && \
		echo "\n$(OK) $(LIBN) : Archive" || \
		echo "\n$(KO) $(LIBN4) : Archive"
	@$(RL) $(NAME) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBN) : Ranlib" || \
		echo "$(KO) $(LIBN4) : Ranlib"


asm: $(OBJS_ALL)
	@$(foreach file, $(SRCS), \
		$(CC) $(CFLAGS) -S -masm=intel -fverbose-asm $(SRC_PATH)/$(file) -o $(SRC_PATH)/$(file:.c=.s) && \
		echo "$(OK) $(LIBN) $(file:.c=.s) asm généré." || \
		echo "$(KO) $(LIBN) $(file:.c=.s) erreur asm.";)
	@$(MAKE) -C $(LIBFT_DIRNAME) -j asm

clean: .pclean
	@$(RM_OBJS)
	@$(MAKE) -C $(LIBFT_DIRNAME) clean

fclean: .pfclean
	@$(RM_LIB)
	@$(MAKE) -C $(LIBFT_DIRNAME) fclean

.pclean:
	@$(RM_OBJS) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBN) : Suppression des fichiers objets." || \
		echo "$(KO) $(LIBN) : Suppression des fichiers objets."

.pfclean: .pclean
	@$(RM_LIB) > /dev/null 2>&1 && \
		echo "$(OK) $(LIBN) : Suppression de l'archive." || \
		echo "$(KO) $(LIBN) : Suppression de l'archive."

re: fclean $(NAME)

.PHONY: all bonus clean fclean re
