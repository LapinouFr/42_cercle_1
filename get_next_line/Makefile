MAKEFLAGS 		+= --no-print-directory
MAKEFLAGS 		+= --silent


# Dossiers
CURRENT_DIR     = $(shell pwd)
PARENT_DIR      = $(shell dirname $(shell pwd))
TEST_DIRNAME 	= test
SAVE_DIRNAME 	= save
USAVE_DIRNAME 	= .save
WORK_DIRNAME	= src

WORK_PATH		:= $(CURRENT_DIR)/$(WORK_DIRNAME)
TEST_PATH		:= $(CURRENT_DIR)/$(TEST_DIRNAME)
SAVE_PATH		:= $(CURRENT_DIR)/$(SAVE_DIRNAME)
USAVE_PATH		:= $(CURRENT_DIR)/$(USAVE_DIRNAME)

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

OK		:= $(GR)[OK]$(RST)
OK2		:= $(GR)[✅]$(RST)
KO		:= $(RD)[🚩]$(RST)

GWD 	:= git -C $(WORK_DIRNAME)
GSV 	:= git -C $(SAVE_DIRNAME)

all:
	@$(MAKE) -C $(WORK_PATH) all

%.c:
	@# Cette règle explicite empêche 'No rule to make target' sur les fichiers .c

# Nettoyage
.PHONY: clean fclean

.clean_o:
	@if [ $$(find . -name "*.o" | wc -l) = 0 ]; then \
		echo "$(OK) Aucun fichier .o à supprimer"; \
	else \
		echo "$(OK2) Suppression des fichiers *.o"; \
		find . -name "*.o" -type f -delete; \
	fi

.clean_a:
	@if [ $$(find . -name "*.a" | wc -l) = 0 ]; then \
		echo "$(OK) Aucun fichier .a à supprimer"; \
	else \
		echo "$(OK2) Suppression des fichiers *.a"; \
		find . -name "*.a" -type f -delete; \
	fi

.clean_s:
	@if [ $$(find . -name "*.s" | wc -l) = 0 ]; then \
		echo "$(OK) Aucun fichier .s à supprimer"; \
	else \
		echo "$(OK2) Suppression des fichiers *.s"; \
		find . -name "*.s" -type f -delete; \
	fi

.clean_d:
	@if [ $$(find . -name "*.d" | wc -l) = 0 ]; then \
		echo "$(OK) Aucun fichier .d à supprimer"; \
	else \
		echo "$(OK2) Suppression des fichiers *.d"; \
		find . -name "*.d" -type f -delete; \
	fi

clean: .clean_o .clean_s .clean_d
	@find . -name "*.out" -type f -delete
	@find . -name "*.so" -type f -delete

fclean: clean .clean_a

# Sauvegarde depuis 42
.PHONY: 42savegithub 42savevogue 42saveall

.sync42up:
	@if [ "$$(basename $$PWD)" = "$(SAVE_DIRNAME)" ]; then \
		echo "$(KO) Erreur up : Dossier incorrect."; \
		exit 1; \
	fi
	@if $(GWD) diff --quiet && $(GWD) diff --cached --quiet && [ -z "$$($(GWD) status --porcelain --untracked-files=no)" ] && [ -z "$$($(GWD) status --porcelain -u)" ] && $(GWD) fetch --quiet && [ "$$($(GWD) rev-parse HEAD)" = "$$($(GWD) rev-parse @{u})" ]; then \
		echo "$(OK) Le projet 42 est propre : rien à faire"; \
		exit 0; \
	else \
		$(GWD) add . > /dev/null 2>&1 && \
			echo "$(OK) Work add $(WORK_DIRNAME)/." || \
			echo "$(KO) Work add $(WORK_DIRNAME)/."; \
		$(GWD) commit -m "Commit from my Makefile =^.^=" > /dev/null 2>&1 && \
			echo "$(OK) Work commit $(WORK_DIRNAME)/." || \
			echo "$(KO) Work commit $(WORK_DIRNAME)/."; \
		$(GWD) push > /dev/null 2>&1 && \
			echo "$(OK) Work push $(WORK_DIRNAME)/." || \
			echo "$(KO) Work push $(WORK_DIRNAME)/."; \
	fi

# Mettre de cote la derniere sauvegarde avant push en cas de fausse manip
.dosavelast:
	@if [ ! -d "$(USAVE_PATH)" ]; then \
		mkdir -p "$(USAVE_PATH)"; \
		echo "$(OK) Dossier $(USAVE_PATH) créé."; \
	fi; \
	TMPFILE=$$(mktemp /tmp/rsync.XXXXXX); \
	rsync -a --delete --exclude=".git"  --exclude=".vscode" --exclude="*.a" --exclude="*.o" --exclude="*.s" --exclude="*.d" --exclude="*.main.*" "$(SAVE_PATH)/" "$(USAVE_PATH)/" --itemize-changes > $$TMPFILE; \
	if [ -s $$TMPFILE ]; then \
		echo "[📂] Synchronisation effectuée dans $(USAVE_DIRNAME)"; \
	else \
		echo "$(OK) Rien à synchroniser dans $(USAVE_DIRNAME)"; \
	fi; \
	rm -f $$TMPFILE

.dosave:
	@if [ ! -d "$(SAVE_PATH)" ]; then \
		mkdir -p "$(SAVE_PATH)"; \
		echo "$(OK) Dossier $(SAVE_PATH) créé"; \
	fi; \
	if [ ! -d "$(SAVE_PATH)/.git" ]; then \
		cd "$(SAVE_PATH)" && git init > /dev/null 2>&1; \
		echo "$(OK) Git initialisé dans $(USAVE_DIRNAME)"; \
	fi
	@TMPFILE=$$(mktemp /tmp/rsync.XXXXXX); \
	rsync -a --delete "$(CURRENT_DIR)/Makefile" "$(SAVE_PATH)/Makefile" --itemize-changes > $$TMPFILE; \
	rsync -a --delete --exclude=".git"  --exclude=".vscode" --exclude="*.a" --exclude="*.o" --exclude="*.s" --exclude="*.d" --exclude="*.main.*" "$(WORK_PATH)/" "$(SAVE_PATH)/$(WORK_DIRNAME)" --itemize-changes > $$TMPFILE; \
	rsync -a --delete --exclude="testfiles" --exclude=".git"  --exclude=".vscode" --exclude="*.a" --exclude="*.o" --exclude="*.s" --exclude="*.d" --exclude="*.main.*" "$(TEST_PATH)/" "$(SAVE_PATH)/$(TEST_DIRNAME)" --itemize-changes > $$TMPFILE; \
	if [ -s $$TMPFILE ]; then \
		echo "[📂] Synchronisation effectuée"; \
	else \
		echo "$(OK) Rien à synchroniser dans $(SAVE_DIRNAME)"; \
	fi; \
	rm -f $$TMPFILE


.syncGHup:
	@if [ "$$(basename $$PWD)" = "$(SAVE_DIRNAME)" ]; then \
		echo "$(KO) Erreur up : Dossier incorrect."; \
		exit 1; \
	fi
	@if ! $(GSV) rev-parse --is-inside-work-tree > /dev/null 2>&1; then \
		echo "$(KO) Erreur : Ce dossier n'est pas un dépôt Git."; \
		exit 1; \
	fi
	@if [ "$$($(GSV) rev-list --count HEAD 2>/dev/null)" -eq 0 ]; then \
		echo "$(KO) Erreur : Dépôt Git sans commit initial."; \
		exit 1; \
	fi
	@if $(GSV) diff --quiet && $(GSV) diff --cached --quiet && [ -z "$$($(GSV) status --porcelain --untracked-files=no)" ] && [ -z "$$($(GSV) status --porcelain -u)" ] && $(GSV) fetch --quiet && [ "$$($(GSV) rev-parse HEAD)" = "$$($(GSV) rev-parse @{u})" ]; then \
		echo "$(OK) Le projet 42 est propre : rien à faire"; \
		exit 0; \
	else \
		$(GSV) add . > /dev/null 2>&1 && \
			echo "$(OK) Save add $(SAVE_DIRNAME)/." || \
			{ echo "$(KO) Save add $(SAVE_DIRNAME)/."; exit 1; }; \
		$(GSV) commit -m "Commit from my Makefile =^.^=" > /dev/null 2>&1 && \
			echo "$(OK) Save commit $(SAVE_DIRNAME)/." || \
			{ echo "$(KO) Save commit $(SAVE_DIRNAME)/."; exit 1; }; \
		$(GSV) push > /dev/null 2>&1 && \
			echo "$(OK) Save push $(SAVE_DIRNAME)/." || \
			{ echo "$(KO) Save push $(SAVE_DIRNAME)/."; exit 1; }; \
	fi

42savegithub: fclean .dosavelast .dosave .syncGHup

42savevogue: fclean .dosavelast .dosave .sync42up

42saveall: 42savevogue 42savegithub

