# 1. Gestion de la variable HOSTTYPE
ifeq ($(HOSTTYPE),)
    HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

# 2. Noms des cibles
NAME        = libft_malloc_$(HOSTTYPE).so
LINK_NAME   = libft_malloc.so

# 3. Compilation et Options
CC          = cc
# Ajout de -Ilibft/includes (ou -Ilibft selon ta structure) pour les headers de ta libft
CFLAGS      = -Wall -Wextra -Werror -fPIC -Iinclude -Ilibft

# 4. Chemins vers la Libft
LIBFT_DIR   = libft
LIBFT       = $(LIBFT_DIR)/libft.a

# 5. Dossiers et Fichiers Malloc
SRC_DIR     = src
OBJ_DIR     = obj

SRCS        = $(shell find $(SRC_DIR) -name "*.c" 2>/dev/null)
OBJS        = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# 6. Règles Principales
all: $(NAME)

# Cette règle force la vérification du Makefile de la libft à chaque fois
$(LIBFT):
	@echo "📚 Compilation de la libft..."
	@make -C $(LIBFT_DIR)

# La cible principale dépend maintenant de $(OBJS) ET de $(LIBFT)
$(NAME): $(LIBFT) $(OBJS)
	@echo "🛠️  Création de la bibliothèque partagée $(NAME)..."
	$(CC) $(CFLAGS) -shared $(OBJS) $(LIBFT) -o $(NAME)
	@echo "🔗 Création du lien symbolique $(LINK_NAME) -> $(NAME)..."
	ln -sf $(NAME) $(LINK_NAME)
	@echo "✅ Compilation réussie !"

# Compilation des fichiers objets de ton malloc
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "📦 Compilation de $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# 7. Nettoyage
clean:
	@echo "🧹 Suppression des fichiers objets de Malloc..."
	rm -rf $(OBJ_DIR)
	@echo "🧹 Nettoyage de la libft..."
	@make -C $(LIBFT_DIR) clean

fclean: clean
	@echo "🗑️  Suppression de la bibliothèque et du lien symbolique..."
	rm -f $(NAME)
	rm -f $(LINK_NAME)
	@echo "🗑️  Suppression de libft.a..."
	@make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
