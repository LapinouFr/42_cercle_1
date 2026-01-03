MAKEFLAGS 		+= --no-print-directory
MAKEFLAGS 		+= --silent

# =============================== Variables ===============================
#SRC         = ../src/
BSIZE		= -D BUFFER_SIZE=10

NAME        = gnl

CC          = clang
CFLAGS      = -Wall -Wextra -Werror $(BSIZE)
AFLAGS		= -S -masm=intel -fverbose-asm
SRC 		= $(abspath ../src)
#SRCS 	= $(abspath main.c) $(abspath $(SRC)/get_next_line.c) $(abspath $(SRC)/get_next_line_utils.c)

SRCS        = main.c \
              $(SRC)/get_next_line_utils.c \
              $(SRC)/get_next_line.c

#SRCS        = main.c \
              get_next_line_utils.c \
              get_next_line.c
OBJ_DIR     = obj/
ASM_DIR     = asm/

OBJS        = $(addprefix $(OBJ_DIR), $(notdir $(SRCS:.c=.o)))
HEADERS     = $(SRC)/get_next_line.h

# ============================= Options Debug =============================

ifneq (,$(filter debug,$(MAKECMDGOALS)))
	CFLAGS += -D DEBUG=1
endif

ifneq (,$(filter ef v a1 a2 m1 m2 t,$(MAKECMDGOALS)))
	CFLAGS += 	-pedantic \
				-pedantic-errors \
				-Wshadow \
				-g3 -O0 \
				-fno-omit-frame-pointer \
				-fdiagnostics-color=always
endif

ifneq (,$(filter ef,$(MAKECMDGOALS)))
	LDFLAGS += -L$(HOME)/local/lib -lefence
	CFLAGS += -I$(HOME)/local/include
else
	ifneq (,$(filter v,$(MAKECMDGOALS)))
		CFLAGS += -fdebug-prefix-map=$(SRC)=. 
		VFLAG = valgrind -s \
				--track-origins=yes \
				--leak-check=full \
				--track-fds=all \
				--show-leak-kinds=all \
				--fair-sched=yes \
				--leak-resolution=high \
				--show-reachable=yes
	else
		ifneq (,$(filter a1 a2 m1 m2 t,$(MAKECMDGOALS)))
			CFLAGS  += 	-fsanitize-recover  \
						-fstack-protector-strong \
						-fsanitize=alignment,pointer-overflow
			ifneq (,$(filter a1,$(MAKECMDGOALS)))
				CFLAGS += -fsanitize=address,undefined,leak,bounds
			endif
			ifneq (,$(filter a2,$(MAKECMDGOALS)))
				CFLAGS += -fsanitize=signed-integer-overflow -Weverything
			endif
			ifneq (,$(filter m1,$(MAKECMDGOALS)))
				CFLAGS += -fsanitize=undefined,memory,bounds
			endif
			ifneq (,$(filter m2,$(MAKECMDGOALS)))
				CFLAGS += -fsanitize=signed-integer-overflow -Weverything
			endif    
			ifneq (,$(filter t,$(MAKECMDGOALS)))
				CFLAGS += -fsanitize=thread,signed-integer-overflow,undefined,leak,bounds -Weverything
			endif
		endif    
	endif
endif

all: $(NAME)

debug:
	@echo "\n[END] ==============> Debug mode\n"
	
a1 :
	@echo "\n[END] ==============> ASan Level 1\n"

a2 :
	@echo "\n[END] ==============> ASan Level 2\n"

m1 :
	@echo "\n[END] ==============> MSan Level 1\n"

m2 :
	@echo "\n[END] ==============> MSan Level 2\n"

v :
	@echo "\n[END] ==============> Valgrind\n"

ef :
	@echo "\n[END] ==============> Electric fence\n"

# =============================== Obj ================================

# Linkage
$(NAME): $(OBJS)
	@echo "flags : $(CFLAGS)\n"
	@echo "launch opts : $(VFLAG)\n"
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)

# Compilation
$(OBJ_DIR)main.o: main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compilation
$(OBJ_DIR)%.o: $(SRC)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)


# =============================== Asm ================================

asm: clean-asm $(ASM_DIR) $(addprefix $(ASM_DIR), $(notdir $(SRCS:.c=.s)))

$(ASM_DIR)%.s: %.c | $(ASM_DIR)
	$(CC) $(CFLAGS) $(AFLAGS) -S $< -o $@

$(ASM_DIR)%.s: $(SRC)/%.c | $(ASM_DIR)
	$(CC) $(CFLAGS) $(AFLAGS) -S $< -o $@

$(ASM_DIR):
	mkdir -p $(ASM_DIR)

# =============================== Règles ================================

clean:
	clear
	rm -rf $(OBJ_DIR)

clean-asm:
	rm -rf $(ASM_DIR)

fclean: clean clean-asm
	rm -f $(NAME)

clean-test:
	@rm -rf testfiles/

re: fclean all

# =============================== Exécution ===============================

run: fclean
	$(MAKE) $(NAME) CFLAGS="$(CFLAGS)" LDFLAGS="$(LDFLAGS)"
	$(VFLAG) ./$(NAME)

megatest:
	$(MAKE) run ef
	$(MAKE) run v
	$(MAKE) run a1
	$(MAKE) run a2
	$(MAKE) run m1
	$(MAKE) run m2

# =============================== Phonies ===============================

.PHONY: debug a1 a2 m1 m2 t v ef
.PHONY: all clean clean-asm fclean re asm clean-test run megatest
