/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef RAYCASTER_H
# define RAYCASTER_H

# include <SDL2/SDL.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include <fcntl.h>
# include <unistd.h>
# include <time.h>

# include "src/libft/libft.h"
# include "src/maze/maze.h"

# define RENDER_WIDTH 640
# define RENDER_HEIGHT 360
# define WINDOW_WIDTH 1280
# define WINDOW_HEIGHT 720
# define TEX_SIZE 64
# define MINIMAP_SCALE 3
# define MINI_VIEW 44
# define MINI_SIZE 140
# define MAX_SPRITES 256
# define THEME_COUNT 9
# define WEAPON_COUNT 8
# define WEAPON_FRAMES 6
# define ABILITY_COUNT 3
# define SKILL_COUNT 12
# define SKILL_ABILITY_BASE 9
# define LOOT_BOXES 4
# define SAVE_PATH "campaign.sav"
# define SAVE_MAGIC 0x52415943u
# define SAVE_VERSION 2
# define ENEMY_TYPE_COUNT 7
# define BOSS_LEVEL_STEP 3
# define PROJECTILE_SPEED 5.5
# define PROJECTILE_LIFE 3.0
# define PRESET_COUNT 10
# define WALL_VARIANTS 3
# define WALL_TEXTURE_COUNT 27
# define PLAYER_RADIUS 0.22
# define WALK_SPEED 3.0
# define RUN_SPEED 4.8
# define ROT_SPEED 2.2
# define MAX_DEPTH 22.0
# define FOV_PLANE 0.72
# define PI 3.14159265358979323846

typedef enum e_sprite_type
{
	SPR_BARREL,
	SPR_LAMP,
	SPR_HEALTH,
	SPR_AMMO,
	SPR_SHELLS,
	SPR_SMG_AMMO,
	SPR_RIFLE_AMMO,
	SPR_RAIL_AMMO,
	SPR_PLASMA_AMMO,
	SPR_FUEL,
	SPR_DOUBLE_AMMO,
	SPR_ARMOR,
	SPR_LURKER,
	SPR_SMILER,
	SPR_BRUTE,
	SPR_STALKER,
	SPR_SPITTER,
	SPR_SENTINEL,
	SPR_WARDEN,
	SPR_PROJECTILE,
	SPR_LOOTBOX,
	SPR_EXIT,
	SPR_COUNT
}	t_sprite_type;

typedef enum e_weapon
{
	WEAPON_PISTOL,
	WEAPON_SHOTGUN,
	WEAPON_SMG,
	WEAPON_RIFLE,
	WEAPON_RAILGUN,
	WEAPON_PLASMA,
	WEAPON_FLAMER,
	WEAPON_DOUBLE
}	t_weapon;

typedef enum e_ability
{
	ABILITY_DASH,
	ABILITY_SHOCK,
	ABILITY_HEAL
}	t_ability;

typedef enum e_game_mode
{
	MODE_EXPLORE,
	MODE_CAMPAIGN,
	MODE_KILL_ALL,
	MODE_DEBUG,
	MODE_COUNT
}	t_game_mode;

typedef enum e_menu_screen
{
	MENU_CLOSED,
	MENU_MAIN,
	MENU_MAPS,
	MENU_CONFIG,
	MENU_WEAPONS,
	MENU_SKILLS,
	MENU_LOADOUT,
	MENU_MODES
}	t_menu_screen;

typedef enum e_obj
{
	OBJ_NONE,
	OBJ_HUNT,
	OBJ_SCAVENGE,
	OBJ_BOSS,
	OBJ_COUNT
}	t_obj;

typedef enum e_rarity
{
	RARITY_COMMON,
	RARITY_RARE,
	RARITY_EPIC,
	RARITY_COUNT
}	t_rarity;

typedef enum e_sfx
{
	SFX_SHOT,
	SFX_HIT,
	SFX_HURT,
	SFX_LOOT,
	SFX_BOSS,
	SFX_COUNT
}	t_sfx;

typedef enum e_skill_stat
{
	SKILL_HP,
	SKILL_ARMOR,
	SKILL_REGEN,
	SKILL_DAMAGE,
	SKILL_FIRE_RATE,
	SKILL_CRIT,
	SKILL_SPEED,
	SKILL_AMMO,
	SKILL_MAGNET,
	SKILL_ACTIVE
}	t_skill_stat;

typedef struct s_skill
{
	const char	*name;
	int			parent;
	int			cost;
	int			stat;
	int			value;
	const char	*description;
}	t_skill;

typedef struct s_enemy_stat
{
	const char	*name;
	int			health;
	int			damage;
	int			score;
	double		speed;
	double		reach;
	double		scale;
	double		cooldown;
	double		range;
}	t_enemy_stat;

typedef struct s_weapon_stat
{
	int			damage;
	int			pellets;
	double		spread;
	double		cooldown;
	double		range;
	int			ammo_cost;
	const char	*name;
	int			max_ammo;
	int			pickup_ammo;
	const char	*ammo_name;
}	t_weapon_stat;

typedef struct s_ability_stat
{
	const char	*name;
	double		cooldown;
	int			value;
	double		radius;
}	t_ability_stat;

typedef struct s_menu
{
	int			open;
	int			screen;
	int			cursor;
	int			map;
	int			width;
	int			height;
	int			rooms;
	int			hidden;
	int			complexity;
	int			theme;
	int			room_tex;
	int			seed;
	int			seed_set;
	int			mode;
	int			loadout_tab;
}	t_menu;

typedef struct s_palette
{
	int			mul[3];
	uint32_t	accent;
	uint32_t	ambient;
}	t_palette;

typedef struct s_texture
{
	int			width;
	int			height;
	uint32_t	*pixels;
}	t_texture;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	x_plane;
	double	y_plane;
	double	pitch;
	double	bob_phase;
	double	bob_amount;
	double	hurt_timer;
	int		health;
	int		armor;
	int		ammo[WEAPON_COUNT];
	int		score;
	int		alive;
	int		xp;
	int		level;
	int		points;
	int		skills;
	int		weapons;
	double	regen_timer;
}	t_player;

typedef struct s_progress
{
	int	health;
	int	armor;
	int	score;
	int	ammo[WEAPON_COUNT];
	int	xp;
	int	level;
	int	points;
	int	skills;
	int	weapon;
	int	mode;
	int	engine_level;
	int	campaign_seed;
	int	weapons;
	int	objective;
	int	obj_target;
	int	obj_progress;
	int	obj_done;
}	t_progress;

typedef struct s_save
{
	unsigned int	magic;
	int				version;
	unsigned int	seed;
	int				campaign_seed;
	int				engine_level;
	int				mode;
	int				weapon;
	int				theme;
	int				width;
	int				height;
	int				rooms;
	int				hidden;
	int				complexity;
	int				room_textures;
	int				is_perfect;
	t_progress		progress;
}	t_save;

typedef struct s_sprite
{
	double	x;
	double	y;
	int		type;
	int		texture;
	int		health;
	int		value;
	int		active;
	int		rarity;
	double	phase;
	double	attack_cd;
	double	hurt_timer;
	double	dist;
	double	vel_x;
	double	vel_y;
	double	life;
	double	open_timer;
}	t_sprite;

typedef struct s_ray
{
	double	cam_x;
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
	double	perp_wall_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

typedef struct s_rect
{
	int	x;
	int	y;
	int	w;
	int	h;
}	t_rect;

typedef struct s_line
{
	int			x0;
	int			y0;
	int			x1;
	int			y1;
	uint32_t	color;
}	t_line;

typedef struct s_text
{
	int			x;
	int			y;
	int			scale;
	uint32_t	color;
}	t_text;

typedef struct s_seg
{
	double	x0;
	double	y0;
	double	x1;
	double	y1;
}	t_seg;

typedef struct s_aim
{
	double	dx;
	double	dy;
	double	dist;
	double	dot;
}	t_aim;

typedef struct s_chase
{
	double	dx;
	double	dy;
	double	dist;
	double	nx;
	double	ny;
}	t_chase;

typedef struct s_bmp
{
	int			width;
	int			height;
	int			bpp;
	int			row_size;
	uint32_t	offset;
}	t_bmp;

typedef struct s_floorctx
{
	double		ray_x0;
	double		ray_y0;
	double		ray_x1;
	double		ray_y1;
	double		pos_z;
	int			horizon;
	int			base_shade;
	int			start;
	int			end;
	int			step;
	t_texture	*tex;
}	t_floorctx;

typedef struct s_floorrow
{
	double		step_x;
	double		step_y;
	double		fx;
	double		fy;
	double		row_dist;
	int			shade;
	uint32_t	*row;
	t_texture	*tex;
}	t_floorrow;

typedef struct s_wallcol
{
	t_texture	*tex;
	double		wall_x;
	double		step;
	double		tex_pos;
	int			tex_x;
	int			shade;
	int			start;
}	t_wallcol;

typedef struct s_spriteview
{
	t_sprite	*s;
	t_texture	*tex;
	double		tx;
	double		ty;
	int			screen_x;
	int			full_h;
	int			h;
	int			w;
	int			top;
	int			left;
	int			bottom;
	int			shade;
}	t_spriteview;

typedef struct s_engine
{
	SDL_Window		*pwindow;
	SDL_Renderer	*prenderer;
	SDL_Texture		*screen_texture;
	uint32_t		*pixels;
	int				pitch;
	t_texture		walls[WALL_TEXTURE_COUNT];
	t_texture		floors[THEME_COUNT];
	t_texture		ceilings[THEME_COUNT];
	t_texture		sprites[SPR_COUNT];
	t_texture		weapon[WEAPON_COUNT * WEAPON_FRAMES];
	float			z_buffer[RENDER_WIDTH];
	t_player		player;
	t_maze			map_data;
	t_maze			*map;
	t_sprite		sprite_list[MAX_SPRITES];
	int				sprite_order[MAX_SPRITES];
	int				sprite_count;
	int				sprite_order_count;
	int				theme;
	int				force_theme;
	int				current_weapon;
	int				show_minimap;
	int				mini_x;
	int				mini_y;
	int				running;
	int				won;
	int				dead;
	int				horizon;
	double			time;
	double			dt;
	double			fps;
	double			muzzle_timer;
	double			weapon_anim_timer;
	double			weapon_anim_time;
	double			switch_timer;
	double			switch_time;
	double			shake_timer;
	double			message_timer;
	double			fire_cd;
	double			flash_timer;
	double			boss_alert;
	uint32_t		flash_color;
	double			ability_cd[ABILITY_COUNT];
	int				sfx_last;
	char			message[64];
	int				prev_weapon;
	int				mouse_look;
	int				game_mode;
	int				level;
	int				kills;
	int				level_kills;
	int				enemies_total;
	int				campaign_seed;
	int				on_exit;
	int				intermission;
	int				objective;
	int				obj_target;
	int				obj_progress;
	int				obj_done;
	t_menu			menu;
}	t_engine;

typedef uint32_t	t_pixelfn(int x, int y, int seed);

/* Game -------------------------------------------------------------------- */
int				ft_run(int argc, char **argv);
int				ft_init_game(t_engine *engine, int argc, char **argv);
int				ft_load_map(t_engine *engine, int argc, char **argv);
void			ft_apply_mode(t_maze *map, int argc, char **argv);
void			ft_cleanup_game(t_engine *engine);
void			ft_progress_capture(t_engine *engine, t_progress *p);
void			ft_progress_restore(t_engine *engine, t_progress *p);
void			ft_save_game(t_engine *engine);
int				ft_load_game(t_engine *engine);
int				ft_try_load_campaign(t_engine *engine, int argc, char **argv);
int				ft_apply_save_map(t_engine *engine, t_save *s);
void			ft_apply_save_state(t_engine *engine, t_save *s);
void			ft_save_fill(t_engine *engine, t_save *s);
void			ft_objective_init(t_engine *engine);
void			ft_objective_add(t_engine *engine, int amount);
int				ft_objective_ready(t_engine *engine);
void			ft_objective_boss_gate(t_engine *engine);
void			ft_objective_text(t_engine *engine, char *buf, int size);
void			ft_intermission_start(t_engine *engine);
void			ft_intermission_finish(t_engine *engine);
void			ft_run_summary(t_engine *engine);

/* Parsing ---------------------------------------------------------------- */
int				ft_parse_map(t_maze *map, int fd);
int				ft_assign_maze_value(t_maze *map, char *str);
int				ft_set_maze_val(t_maze *map, char **split);
int				ft_default_map(t_maze *map);
void			ft_init_maze_struct(t_maze *map);
int				ft_map_config(t_maze *map);

/* Player ---------------------------------------------------------------- */
void			ft_init_player(t_player *player, t_maze maze);
void			ft_player_stats(t_player *player);
void			ft_rotate_player(t_player *player, double angle);
void			ft_validate_exit(t_maze *maze);
void			ft_reset_game(t_engine *engine);
void			ft_update_player(t_engine *engine);
void			ft_check_exit(t_engine *engine);

/* Engine ---------------------------------------------------------------- */
int				ft_init_engine(t_engine *engine);
void			ft_destroy_engine(t_engine *engine);
void			ft_free_textures(t_engine *engine);

/* Textures -------------------------------------------------------------- */
int				ft_texture_new(t_texture *tex, int w, int h);
void			ft_texture_free(t_texture *tex);
const char		*ft_theme_name(int theme);
void			ft_fill_texture(t_texture *tex, t_pixelfn *fn, int seed);
int				ft_noise2(int x, int y, int seed);
uint32_t		ft_rgb(int r, int g, int b);
uint32_t		ft_rgba(int r, int g, int b, int a);
int				ft_mix(int src, int dst, int alpha);
void			ft_tex_set(t_texture *tex, int x, int y, uint32_t color);
void			ft_tex_rect(t_texture *tex, t_rect r, uint32_t color);
void			ft_tex_disc(t_texture *tex, t_rect box, uint32_t color);
void			ft_tex_line(t_texture *tex, t_line line);
int				ft_load_bmp(t_texture *texture, const char *path);
int				ft_load_stone(t_texture *tex);
void			ft_gen_stone(t_texture *tex, int seed);
void			ft_gen_brick(t_texture *tex, int seed);
void			ft_gen_tech(t_texture *tex, int seed);
void			ft_gen_wood(t_texture *tex, int seed);
void			ft_gen_marble(t_texture *tex, int seed);
void			ft_gen_hell(t_texture *tex, int seed);
void			ft_gen_backrooms(t_texture *tex, int seed);
void			ft_gen_office(t_texture *tex, int seed);
void			ft_gen_pool(t_texture *tex, int seed);
void			ft_gen_garage(t_texture *tex, int seed);
void			ft_gen_mall(t_texture *tex, int seed);
void			ft_gen_industrial(t_texture *tex, int seed);
void			ft_gen_hospital(t_texture *tex, int seed);
void			ft_gen_subway(t_texture *tex, int seed);
void			ft_gen_hotel(t_texture *tex, int seed);
uint32_t		ft_tint_color(int theme, uint32_t color);
void			ft_tint_texture(t_texture *tex, int theme, int variant);
void			ft_weather_texture(t_texture *tex, int seed);
uint32_t		ft_theme_accent(int theme);
uint32_t		ft_theme_atmosphere(int theme);
int				ft_generate_textures(t_engine *engine);
int				ft_generate_walls(t_engine *engine);
int				ft_generate_floors(t_engine *engine);
int				ft_generate_sprites(t_engine *engine);
int				ft_generate_weapon(t_engine *engine);
uint32_t		ft_tile_pixel(int x, int y, int seed);
uint32_t		ft_cobble_pixel(int x, int y, int seed);
uint32_t		ft_grate_pixel(int x, int y, int seed);
uint32_t		ft_planks_pixel(int x, int y, int seed);
uint32_t		ft_lava_pixel(int x, int y, int seed);
uint32_t		ft_carpet_pixel(int x, int y, int seed);
uint32_t		ft_pool_pixel(int x, int y, int seed);
uint32_t		ft_concrete_pixel(int x, int y, int seed);
uint32_t		ft_checker_pixel(int x, int y, int seed);
uint32_t		ft_metal_pixel(int x, int y, int seed);
uint32_t		ft_linoleum_pixel(int x, int y, int seed);
uint32_t		ft_asphalt_pixel(int x, int y, int seed);
uint32_t		ft_wood_pixel(int x, int y, int seed);
void			ft_gen_barrel(t_texture *tex);
void			ft_gen_lamp(t_texture *tex);
void			ft_gen_health(t_texture *tex);
void			ft_gen_ammo(t_texture *tex);
void			ft_gen_shells(t_texture *tex);
void			ft_gen_smg_ammo(t_texture *tex);
void			ft_gen_rifle_ammo(t_texture *tex);
void			ft_gen_rail_ammo(t_texture *tex);
void			ft_gen_plasma_ammo(t_texture *tex);
void			ft_gen_fuel(t_texture *tex);
void			ft_gen_double_ammo(t_texture *tex);
void			ft_gen_armor(t_texture *tex);
void			ft_gen_lurker(t_texture *tex);
void			ft_gen_smiler(t_texture *tex);
void			ft_gen_brute(t_texture *tex);
void			ft_gen_stalker(t_texture *tex);
void			ft_gen_spitter(t_texture *tex);
void			ft_gen_sentinel(t_texture *tex);
void			ft_gen_warden(t_texture *tex);
void			ft_gen_projectile(t_texture *tex);
void			ft_gen_lootbox(t_texture *tex);
void			ft_gen_exit(t_texture *tex);
void			ft_gen_weapon(t_texture *tex, int weapon, int firing);
int				ft_weapon_kick(int frame);
void			ft_gen_rifle(t_texture *tex, int frame);
void			ft_gen_railgun(t_texture *tex, int frame);
void			ft_gen_plasma(t_texture *tex, int frame);
void			ft_gen_flamer(t_texture *tex, int frame);
void			ft_gen_double(t_texture *tex, int frame);
t_enemy_stat	*ft_enemy_info(int type);
const char		*ft_enemy_name(int type);
int				ft_is_enemy_type(int type);
int				ft_is_boss_type(int type);
int				ft_pick_enemy(void);
t_sprite		*ft_boss_sprite(t_engine *engine);
void			ft_spawn_boss(t_engine *engine);
t_weapon_stat	*ft_weapon_info(int weapon);
const char		*ft_weapon_name(int weapon);
int				ft_weapon_unlocked(t_engine *engine, int weapon);
int				ft_first_unlocked(t_engine *engine);
void			ft_unlock_weapon(t_engine *engine, int weapon);
int				ft_weapon_switch(t_engine *engine, int weapon);

/* Skills ---------------------------------------------------------------- */
const t_skill	*ft_skill_info(int skill);
const char		*ft_skill_name(int skill);
int				ft_xp_next(int level);
void			ft_gain_xp(t_engine *engine, int amount);
int				ft_skill_has(t_engine *engine, int skill);
int				ft_skill_available(t_engine *engine, int skill);
int				ft_skill_buy(t_engine *engine, int skill);
int				ft_skill_max_health(t_engine *engine);
int				ft_skill_reduce_damage(t_engine *engine, int damage);
int				ft_skill_damage(t_engine *engine, int base);
double			ft_skill_cooldown(t_engine *engine, double base);
double			ft_skill_speed(t_engine *engine);
int				ft_skill_pickup_ammo(t_engine *engine, int base);
double			ft_skill_pickup_range(t_engine *engine);
int				ft_skill_crit(t_engine *engine, int damage);
void			ft_skill_regen(t_engine *engine, double dt);
void			ft_skill_apply(t_engine *engine, int skill);

/* Abilities ------------------------------------------------------------- */
t_ability_stat	*ft_ability_info(int ability);
const char		*ft_ability_name(int ability);
double			ft_ability_cooldown(int ability);
int				ft_ability_ready(t_engine *engine, int ability);
void			ft_use_ability(t_engine *engine, int ability);
void			ft_update_abilities(t_engine *engine, double dt);
int				ft_ability_unlocked(t_engine *engine, int ability);
int				ft_ability_can_use(t_engine *engine, int ability);
char			ft_ability_key(int ability);

/* Raycasting ------------------------------------------------------------ */
int				ft_is_wall_char(char c);
int				ft_cell_is_wall(t_maze *map, int x, int y);
int				ft_can_stand(t_maze *map, double x, double y, double radius);
int				ft_line_of_sight(t_maze *map, t_seg seg);
void			ft_init_ray(t_ray *ray, t_player *player, int x);
int				ft_perform_dda(t_ray *ray, t_maze *map);
void			ft_calculate_line(t_ray *ray, int horizon);
int				ft_count_enemies(t_engine *engine);
const char		*ft_mode_name(int mode);
int				ft_try_select_theme(t_engine *engine, int key);
void			ft_next_level(t_engine *engine);
void			ft_cycle_mode(t_engine *engine);
void			ft_init_mode(t_engine *engine);
void			ft_exit_reached(t_engine *engine);

/* Render ---------------------------------------------------------------- */
void			ft_render_frame(t_engine *engine);
void			ft_render_floor_ceiling(t_engine *engine);
void			ft_wallcol_init(t_engine *engine, t_ray *ray, t_wallcol *col);
void			ft_render_walls(t_engine *engine);
void			ft_draw_wall(t_engine *engine, t_ray *ray, int x);
uint32_t		ft_shade(uint32_t color, int factor);
void			ft_put_pixel(t_engine *engine, int x, int y, uint32_t color);
void			ft_blend_pixel(t_engine *engine, int x, int y, uint32_t color);
t_rect			ft_rect(int x, int y, int w, int h);
void			ft_fill_rect(t_engine *engine, t_rect rect, uint32_t color);
void			ft_fill_rect_alpha(t_engine *engine, t_rect rect,
					uint32_t color, int alpha);
void			ft_blit_texture(t_engine *engine, t_texture *tex, t_rect dst,
					int shade);
void			ft_render_weapon(t_engine *engine);

/* Sprites --------------------------------------------------------------- */
void			ft_add_sprite(t_engine *engine, int type, int cx, int cy);
int				ft_spot_free(t_engine *engine, double x, double y);
void			ft_spawn_sprites(t_engine *engine);
void			ft_spawn_lootboxes(t_engine *engine);
void			ft_loot_open(t_engine *engine, t_sprite *s);
void			ft_spawn_exit(t_engine *engine);
void			ft_update_sprites(t_engine *engine, double dt);
void			ft_sort_sprites(t_engine *engine);
void			ft_sprite_project(t_engine *engine, t_spriteview *view);
void			ft_render_sprites(t_engine *engine);
void			ft_shoot(t_engine *engine);
void			ft_damage_enemy(t_engine *engine, t_sprite *s, int damage);
void			ft_damage_player(t_engine *engine, int damage);
void			ft_fire_projectile(t_engine *engine, t_sprite *from);
void			ft_update_projectile(t_engine *engine, t_sprite *s, double dt);
void			ft_apply_pickup(t_engine *engine, t_sprite *s);
int				ft_is_pickup_type(int type);
int				ft_pickup_weapon(int type);
int				ft_is_ammo_pickup(int type);
int				ft_ammo_pick(void);
int				ft_loot_rarity_roll(t_engine *engine);
const char		*ft_loot_rarity_name(int rarity);
void			ft_loot_begin(t_engine *engine, t_sprite *s);
void			ft_update_lootbox(t_engine *engine, t_sprite *s, double dt);
void			ft_loot_open(t_engine *engine, t_sprite *s);
void			ft_audio_play(t_engine *engine, int event);
void			ft_fx_flash(t_engine *engine, uint32_t color, double time);

/* HUD and minimap ------------------------------------------------------- */
void			ft_draw_text(t_engine *engine, const char *text, t_text style);
int				ft_text_width(const char *text, int scale);
int				ft_glyph_row(char c, int row);
void			ft_render_hud(t_engine *engine);
void			ft_hud_info(t_engine *engine);
void			ft_hud_abilities(t_engine *engine);
void			ft_hud_objective(t_engine *engine);
void			ft_hud_boss(t_engine *engine);
void			ft_render_overlay(t_engine *engine);
void			ft_render_minimap(t_engine *engine);
void			ft_render_map_layer(t_engine *engine);
void			ft_mini_entities(t_engine *e, t_rect box);
void			ft_render_atmosphere(t_engine *engine);
void			ft_render_debug(t_engine *engine);

/* Menu ------------------------------------------------------------------ */
void			ft_menu_init(t_engine *engine);
void			ft_menu_open(t_engine *engine);
void			ft_menu_close(t_engine *engine);
void			ft_menu_toggle(t_engine *engine);
void			ft_menu_key(t_engine *engine, int key);
void			ft_menu_render(t_engine *engine);
void			ft_menu_pages(t_engine *engine);
void			ft_menu_config(t_engine *engine);
void			ft_menu_modes(t_engine *engine);
void			ft_menu_skills(t_engine *engine);
void			ft_menu_skills_action(t_engine *engine);
void			ft_loadout_page(t_engine *engine);
void			ft_loadout_weapons(t_engine *engine);
void			ft_loadout_passives(t_engine *engine);
void			ft_loadout_actives(t_engine *engine);
void			ft_menu_loadout_action(t_engine *engine);
void			ft_menu_item(t_engine *engine, const char *text, int y,
					int selected);
void			ft_menu_title(t_engine *engine, const char *text);
unsigned int	ft_menu_seed(void);
void			ft_menu_nav(t_engine *engine, int dir);
void			ft_menu_adjust(t_engine *engine, int dir);
void			ft_menu_activate(t_engine *engine);
void			ft_menu_goto(t_engine *engine, int screen, int cursor);
void			ft_menu_mode_action(t_engine *engine);
void			ft_menu_load(t_engine *engine, int preset);
const char		*ft_preset_name(int preset);
void			ft_menu_apply_config(t_engine *engine);
int				ft_rebuild_map(t_engine *engine);
void			ft_menu_step_int(int *value, int dir, int lo, int hi);

/* Events and loop ------------------------------------------------------- */
void			ft_game_loop(t_engine *engine);
void			ft_update_timers(t_engine *engine);
void			ft_handle_events(t_engine *engine);
void			ft_game_key(t_engine *engine, int key);

#endif
