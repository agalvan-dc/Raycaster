NAME        = raycaster
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# Rutas de inclusión (headers)
INCLUDES    = -I. -I./src/libft -I./src/maze

# Flags de SDL2
LDFLAGS  = -lSDL2 -lm

LIBFT_DIR   = src/libft
LIBFT       = $(LIBFT_DIR)/libft.a

SRCS        = main.c \
              src/engine/engine.c \
              src/engine/minimap_renderer.c \
              src/events/event.c \
              src/events/event_loop.c \
              src/parsing/parsing.c \
              src/player/player.c \
	      src/maze/display.c \
              src/maze/ft_42.c \
              src/maze/generator.c \
              src/maze/imperfect.c \
              src/maze/maze.c \
              src/maze/maze_core.c \
              src/maze/utils.c \

OBJS        = $(SRCS:.c=.o)

# Detección del Sistema Operativo para la regla 'install'
UNAME_S := $(shell uname -s)

MAKEFLAGS += -s

all: $(LIBFT) $(NAME)

$(LIBFT):
	@echo "Compilando libft..."
	@$(MAKE) -s -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	@echo "Enlazando $(NAME)..."
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LDFLAGS) -o $(NAME)
	printf "\033[32m✔ $(NAME) compilado con éxito!\033[0m\n"

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@echo "Limpiando archivos objeto..."
	@rm -f $(OBJS)
	@$(MAKE) -s clean -C $(LIBFT_DIR) 2>/dev/null || true
	@if [ -f $(MAZE_DIR)/Makefile ]; then $(MAKE) clean -s -C src/maze; fi
	printf "\033[33mObjetos limpiados.\033[0m\n"

fclean: clean
	@echo "Limpiando binarios..."
	@rm -f $(NAME)
	@$(MAKE) fclean -s -C $(LIBFT_DIR) 2>/dev/null || true
	@if [ -f $(MAZE_DIR)/Makefile ]; then $(MAKE) clean -s -C src/maze; fi
	printf "\033[31mBinarios y ejecutable limpiados.\033[0m\n"

re: fclean all

# Regla para instalar SDL2 según el sistema operativo
install:
	@echo "Detectando sistema operativo para instalar SDL2..."
	@if [ "$(UNAME_S)" = "Linux" ]; then \
		if command -v dnf >/dev/null 2>&1; then \
			echo "Fedora/RHEL detectado. Instalando SDL2..."; \
			sudo dnf install -y SDL2-devel; \
		elif command -v apt-get >/dev/null 2>&1; then \
			echo "Debian/Ubuntu detectado. Instalando SDL2..."; \
			sudo apt-get update && sudo apt-get install -y libsdl2-dev; \
		elif command -v pacman >/dev/null 2>&1; then \
			echo "Arch Linux detectado. Instalando SDL2..."; \
			sudo pacman -S --noconfirm sdl2; \
		else \
			echo "Gestor de paquetes de Linux no soportado. Por favor, instala SDL2 manualmente."; \
		fi; \
	elif [ "$(UNAME_S)" = "Darwin" ]; then \
		if command -v brew >/dev/null 2>&1; then \
			echo "macOS detectado. Instalando SDL2 vía Homebrew..."; \
			brew install sdl2; \
		else \
			echo "Homebrew no está instalado. Instálalo primero (https://brew.sh/) o compila SDL2 manualmente."; \
		fi; \
	else \
		echo "Sistema operativo no soportado por este script automático."; \
	fi

.PHONY: all clean fclean re install
