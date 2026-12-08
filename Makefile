NAME        = raycaster
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -O2
INCLUDES    = -I. -I./src/libft -I./src/maze
LDFLAGS     = -lSDL2 -lm

LIBFT_DIR   = src/libft
LIBFT       = $(LIBFT_DIR)/libft.a

SRCS        = main.c \
              src/game/game.c \
              src/game/mode.c \
              src/game/level.c \
              src/game/ability.c \
              src/game/ability_use.c \
              src/game/ability_unlock.c \
              src/game/weapon_unlock.c \
              src/game/objective.c \
              src/game/objective_util.c \
              src/game/intermission.c \
              src/game/run_summary.c \
              src/game/save.c \
              src/game/save_map.c \
              src/game/save_fill.c \
              src/game/skill.c \
              src/game/skill_apply.c \
              src/game/skill_stats.c \
              src/game/skill_util.c \
              src/game/theme.c \
              src/engine/engine.c \
              src/engine/color.c \
              src/engine/enemy_stats.c \
              src/engine/fx.c \
              src/engine/font.c \
              src/engine/floor_gen.c \
              src/engine/floor_pixels.c \
              src/engine/floor_pixels2.c \
              src/engine/floor_pixels3.c \
              src/engine/debug.c \
              src/engine/hud.c \
              src/engine/hud_ability.c \
              src/engine/hud_info.c \
              src/engine/hud_objective.c \
              src/engine/minimap.c \
              src/engine/minimap_dots.c \
              src/engine/overlay.c \
              src/engine/raycast.c \
              src/engine/ray_dda.c \
              src/engine/ray_init.c \
              src/engine/ray_line.c \
              src/engine/render_atmosphere.c \
              src/engine/render_floor.c \
              src/engine/render_frame.c \
              src/engine/render_pixels.c \
              src/engine/render_rect.c \
              src/engine/render_texture.c \
              src/engine/render_walls.c \
              src/engine/render_weapon.c \
              src/engine/sprite_barrel.c \
              src/engine/sprite_boss.c \
              src/engine/sprite_boss_tex.c \
              src/engine/sprite_damage.c \
              src/engine/sprite_enemy.c \
              src/engine/sprite_enemy2.c \
              src/engine/sprite_crate.c \
              src/engine/sprite_loot.c \
              src/engine/sprite_loot_rarity.c \
              src/engine/sprite_loot_reward.c \
              src/engine/sprite_projectile.c \
              src/engine/sprite_exit.c \
              src/engine/sprite_items.c \
              src/engine/sprite_items2.c \
              src/engine/pickup_map.c \
              src/engine/sprite_pickup.c \
              src/engine/sprite_project.c \
              src/engine/sprite_render.c \
              src/engine/sprite_shoot.c \
              src/engine/sprite_sort.c \
              src/engine/sprite_spawn.c \
              src/engine/sprite_update.c \
              src/engine/sprite_weapon.c \
              src/engine/sprite_weapon2.c \
              src/engine/texture.c \
              src/engine/texture_draw.c \
              src/engine/texture_bmp.c \
              src/engine/texture_generate.c \
              src/engine/texture_noise.c \
              src/engine/texture_stone.c \
              src/engine/texture_weather.c \
              src/engine/theme_palette.c \
              src/engine/wall_backrooms.c \
              src/engine/wall_gen.c \
              src/engine/wall_hospital.c \
              src/engine/wall_hotel.c \
              src/engine/wall_industrial.c \
              src/engine/wall_other.c \
              src/engine/wall_pool.c \
              src/engine/wall_stone.c \
              src/engine/wall_subway.c \
              src/engine/wall_tech.c \
              src/engine/weapon_stats.c \
              src/events/event.c \
              src/events/event_game.c \
              src/events/event_loop.c \
              src/menu/menu.c \
              src/menu/menu_action.c \
              src/menu/menu_adjust.c \
              src/menu/menu_config.c \
              src/menu/menu_input.c \
              src/menu/menu_map.c \
              src/menu/menu_mode.c \
              src/menu/menu_pages.c \
              src/menu/menu_render.c \
              src/menu/menu_seed.c \
              src/menu/menu_skills.c \
              src/menu/menu_loadout.c \
              src/menu/menu_loadout_items.c \
              src/parsing/parsing.c \
              src/parsing/parsing_keys.c \
              src/parsing/default.c \
              src/player/player_init.c \
              src/player/player_reset.c \
              src/player/player_update.c \
              src/maze/display.c \
              src/maze/dungeon.c \
              src/maze/dungeon_corridors.c \
              src/maze/dungeon_exit.c \
              src/maze/dungeon_rooms.c \
              src/maze/dungeon_theme.c \
              src/maze/ft_42.c \
              src/maze/generator.c \
              src/maze/imperfect.c \
              src/maze/maze.c \
              src/maze/maze_core.c \
              src/maze/utils.c

OBJS        = $(SRCS:.c=.o)

TEST_BIN    = tests/test_logic
TEST_SRCS   = tests/test_logic.c \
              src/game/objective.c \
              src/game/objective_util.c \
              src/game/skill.c \
              src/game/skill_apply.c \
              src/game/skill_stats.c \
              src/game/skill_util.c \
              src/engine/enemy_stats.c \
              src/engine/sprite_loot_rarity.c

UNAME_S := $(shell uname -s)

MAKEFLAGS += -s

all: $(LIBFT) $(NAME)
	@echo "Ejecutando $(NAME)..."
	@./$(NAME)

$(LIBFT):
	@echo "Compilando libft..."
	@$(MAKE) -s -C $(LIBFT_DIR)


$(NAME): $(OBJS)
	@echo "Enlazando $(NAME)..."
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LDFLAGS) -o $(NAME)
	printf "\033[32m✔ $(NAME) compilado con éxito!\033[0m\n"

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
		
test: $(TEST_BIN)
	@./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRCS) raycaster.h
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRCS) $(LDFLAGS) -o $(TEST_BIN)

clean:
	@echo "Limpiando archivos objeto..."
	@rm -f $(OBJS) $(TEST_BIN)
	@$(MAKE) -s clean -C $(LIBFT_DIR) 2>/dev/null || true
	printf "\033[33mObjetos limpiados.\033[0m\n"

fclean: clean
	@echo "Limpiando binarios..."
	@rm -f $(NAME)
	@$(MAKE) fclean -s -C $(LIBFT_DIR) 2>/dev/null || true
	printf "\033[31mBinarios y ejecutable limpiados.\033[0m\n"

re: fclean all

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
			echo "Gestor de paquetes no soportado. Instala SDL2 manualmente."; \
		fi; \
	elif [ "$(UNAME_S)" = "Darwin" ]; then \
		if command -v brew >/dev/null 2>&1; then \
			echo "macOS detectado. Instalando SDL2 vía Homebrew..."; \
			brew install sdl2; \
		else \
			echo "Homebrew no está instalado. Instálalo primero."; \
		fi; \
	else \
		echo "Sistema operativo no soportado por este script."; \
	fi

.PHONY: all clean fclean re install test
