MAKEFLAGS 		+= --no-print-directory

TEST_DIRNAME 	= mytests
GH_DIRNAME 		= .gh
LIBFT_DIRNAME	= libft
WORK_DIRNAME	= src

REPO = git@github.com:CapitaineChaos/ft_printf.git

# Dossiers
CURRENT_DIR     = $(shell pwd)
PARENT_DIR      = $(shell dirname $(shell pwd))
WORK_PATH		:= $(CURRENT_DIR)/$(WORK_DIRNAME)
TEST_PATH		:= $(CURRENT_DIR)/$(TEST_DIRNAME)
GH_PATH			:= $(CURRENT_DIR)/$(GH_DIRNAME)
LIBFT_PATH		:= $(WORK_PATH)/$(LIBFT_DIRNAME)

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

OK = $(GR)[OK]$(RST)
KO = $(RD)[🚩]$(RST)

all:
	@$(MAKE) -C $(WORK_PATH) all

%.c:
	@# Cette règle explicite empêche 'No rule to make target' sur les fichiers .c

# Nettoyage
clean:
	@rm -rf *.o  *.a && \
		echo "$(OK) Suppression des fichiers *.o et *.a." || \
		echo "$(KO) Suppression des fichiers *.o et *.a."

	@make -s -C $(WORK_PATH) clean 2>/dev/null && \
		echo "$(OK) Nettoyage dans $(WORK_DIRNAME)." || \
		echo "$(KO) Nettoyage dans $(WORK_DIRNAME)."

	@make -s -C $(LIBFT_PATH) clean 2>/dev/null && \
		echo "$(OK) Nettoyage dans $(LIBFT_DIRNAME)." || \
		echo "$(KO) Nettoyage dans $(LIBFT_DIRNAME)."


fclean:
	@rm -rf *.o  *.a && \
		echo "$(OK) Suppression des fichiers *.o et *.a." || \
		echo "$(KO) Suppression des fichiers *.o et *.a."
	@make -s -C $(WORK_PATH) fclean 2>/dev/null && \
		echo "$(OK) Nettoyage dans $(WORK_DIRNAME)." || \
		echo "$(KO) Nettoyage dans $(WORK_DIRNAME)."
	@make -s -C $(LIBFT_PATH) fclean 2>/dev/null && \
		echo "$(OK) Nettoyage dans $(LIBFT_DIRNAME)." || \
		echo "$(KO) Nettoyage dans $(LIBFT_DIRNAME)."

.PHONY: syncGHup GHdl sync42up 42up 42dl .syncGHdl_
syncGHup:
	@if [ "$$(basename $$PWD)" = "$(GH_DIRNAME)" ]; then \
		echo "$(KO) Erreur up : Dossier incorrect."; \
		exit 1; \
	fi
	@rsync -a --ignore-times $(CURRENT_DIR)/Makefile $(GH_PATH)/ 2>/dev/null && \
		echo "$(OK) rsync de Makefile vers $(GH_DIRNAME)/." || \
		echo "$(KO) rsync de Makefile vers $(GH_DIRNAME)/."
	@rsync -a --ignore-times --exclude='.git' --exclude='*.a' --exclude='*.o' --delete $(WORK_PATH)/ $(GH_PATH)/$(WORK_DIRNAME)/  2>/dev/null && \
		echo "$(OK) rsync de $(WORK_DIRNAME)/ vers $(GH_DIRNAME)/." || \
		echo "$(KO) rsync de $(WORK_DIRNAME)/ vers $(GH_DIRNAME)/."
	@rsync -a --ignore-times --exclude='*.a' --exclude='*.o' --delete $(TEST_PATH)/ $(GH_PATH)/$(TEST_DIRNAME)/ 2>/dev/null && \
		echo "$(OK) rsync de $(TEST_DIRNAME)/ vers $(GH_DIRNAME)/." || \
		echo "$(KO) rsync de $(TEST_DIRNAME)/ vers $(GH_DIRNAME)/."
	@git -C $(GH_PATH) add . > /dev/null 2>&1 && \
		echo "$(OK) GH git add $(GH_DIRNAME)/." || \
		echo "$(KO) GH git add $(GH_DIRNAME)/."
	@git -C $(GH_PATH) commit --allow-empty-message --no-edit > /dev/null 2>&1 && \
		echo "$(OK) GH git commit $(GH_DIRNAME)/." || \
		echo "$(KO) GH git commit $(GH_DIRNAME)/."
	@git -C $(GH_PATH) push > /dev/null 2>&1 && \
		echo "$(OK) GH git push $(GH_DIRNAME)/." || \
		echo "$(KO) GH git push $(GH_DIRNAME)/."

syncGHdl: fclean
	@if [ "$$(basename $$PWD)" = "$(GH_DIRNAME)" ]; then \
		echo "$(KO) Erreur dl : Dossier incorrect."; \
		exit 1; \
	fi
	@git -C $(GH_PATH) fetch > /dev/null 2>&1
	@LOCAL=$$(git -C $(GH_PATH) rev-parse HEAD); \
	REMOTE=$$(git -C $(GH_PATH) rev-parse @{u} 2>/dev/null); \
	RETVAL=$$?; \
	if [ $$RETVAL -ne 0 ]; then \
		echo "$(KO) Erreur dl : Pas de branche upstream configurée."; \
		exit 1; \
	fi; \
	if [ "$$LOCAL" = "$$REMOTE" ]; then \
		echo "$(KO) Erreur dl : Le dépôt est déjà à jour."; \
	else \
		$(MAKE) .syncGHdl_; \
	fi

.syncGHdl_:
	@rsync -a --ignore-times $(GH_PATH)/Makefile $(CURRENT_DIR)/ 2>/dev/null && \
		echo "$(OK) rsync de Makefile." || \
		echo "$(KO) rsync de Makefile."
	@git -C $(GH_PATH) pull > /dev/null 2>&1 && \
		echo "$(OK) 42 git pull $(GH_DIRNAME)/." || \
		echo "$(KO) 42 git pull $(GH_DIRNAME)/."
	@rsync -a --ignore-times --exclude='.git' --delete $(GH_PATH)/$(WORK_DIRNAME)/ $(WORK_PATH)/ 2>/dev/null && \
		echo "$(OK) 42 rsync de $(GH_DIRNAME)/ vers $(WORK_DIRNAME)/." || \
		echo "$(KO) 42 rsync de $(GH_DIRNAME)/ vers $(WORK_DIRNAME)/."
	@rsync -a --ignore-times --delete $(GH_PATH)/$(TEST_DIRNAME)/ $(TEST_PATH)/ 2>/dev/null && \
		echo "$(OK) 42 rsync de $(GH_DIRNAME)/ vers $(TEST_DIRNAME)/." || \
		echo "$(KO) 42 rsync de $(GH_DIRNAME)/ vers $(TEST_DIRNAME)/."

sync42up:
	@if [ "$$(basename $$PWD)" = "$(GH_DIRNAME)" ]; then \
		echo "$(KO) Erreur up : Dossier incorrect."; \
		exit 1; \
	fi
	@git -C $(WORK_DIRNAME) add . > /dev/null 2>&1 && \
		echo "$(OK) 42 git add $(WORK_DIRNAME)/." || \
		echo "$(KO) 42 git add $(WORK_DIRNAME)/."
	@git -C $(WORK_DIRNAME) commit -m "Commit from my Makefile =^.^=" > /dev/null 2>&1 && \
		echo "$(OK) 42 git commit $(WORK_DIRNAME)/." || \
		echo "$(KO) 42 git commit $(WORK_DIRNAME)/."
	@git -C $(WORK_DIRNAME) push > /dev/null 2>&1 && \
		echo "$(OK) 42 git push $(WORK_DIRNAME)/." || \
		echo "$(KO) 42 git push $(WORK_DIRNAME)/."

42up:
	@if [ "$$(basename $$PWD)" = "$(GH_DIRNAME)" ]; then \
		echo "$(KO) Erreur up : Dossier incorrect."; \
		exit 0; \
	fi; \
	$(MAKE) syncGHup; \
	$(MAKE) sync42up


