# Architecture

This document describes how the program is organized, how data moves through it and
where to add or change behaviour.

---

## 1. Layered view

```text
+--------------------------------------------------------------+
|                         main.c                               |
|                    int main(argc, argv)                      |
+------------------------------+-------------------------------+
                               |
                               v
+--------------------------------------------------------------+
|                       game/game.c                            |
|  ft_run -> ft_init_game -> ft_game_loop -> ft_cleanup_game   |
+--------------+-------------------------------+---------------+
               |                               |
               v                               v
+----------------------------+   +-----------------------------+
|      parsing/ + maze/      |   |      engine/ + events/      |
|  config -> t_maze          |   |  SDL, render, sprites, HUD  |
|  seed -> dungeon generator |   |  input, frame loop          |
+----------------------------+   +-----------------------------+
               |                               |
               v                               v
+----------------------------+   +-----------------------------+
|        player/             |   |          libft/             |
|  spawn, movement, stats,   |   |  strings, split, printf,    |
|  exit checks               |   |  get_next_line, atof, ...   |
+----------------------------+   +-----------------------------+
```

`raycaster.h` is the central header: it includes SDL2, libft and `maze.h`, defines the
engine constants, declares all engine structs and prototypes. `src/maze/maze.h` owns the
map and dungeon types.

---

## 2. Initialization sequence

```text
ft_run
  memset(engine, 0)
  ft_init_game
    memset(engine, 0)
    ft_load_map
      engine->map = &engine->map_data
      argc < 2 ? ft_default_map : open + ft_parse_map
      ft_map_config        validate ranges / auto-size marker
      ft_apply_mode        --imperfect -> is_perfect = false
      srand(seed or time ^ pid)
      maze_generator
        dungeon_auto_size  if width/height <= 0
        force odd dimensions
        alloc_grid + init_grid (all WALL)
        alloc_texmap       if room_textures
        dungeon_generate
          dungeon_place_rooms
          dungeon_connect
          dungeon_place_exit
    ft_init_player          find a walkable spawn
    ft_validate_exit        write 'E' with fallback
    ft_init_engine          SDL_Init, window, renderer, streaming texture
    ft_generate_textures    walls, floors, ceilings, sprites, weapon
    ft_spawn_sprites        random entities + exit portal
    set theme/minimap/mouse/running
```

Everything after `ft_init_engine` assumes SDL is initialized. If any step fails, the
program unwinds through `ft_cleanup_game` and returns `1`.

### Why `map_data` is embedded

`t_engine` owns a `t_maze map_data` and a `t_maze *map` pointer to it. This avoids a
separate allocation and keeps the engine struct self-contained:

```c
engine->map = &engine->map_data;
```

The pointer is used everywhere so the map could later be swapped without rewriting the
renderer.

---

## 3. Game loop

`ft_game_loop` in `src/events/event_loop.c`:

```text
prev = SDL_GetTicks()
while running:
    now  = SDL_GetTicks()
    dt   = (now - prev) / 1000
    dt   = min(dt, 0.05)
    prev = now
    time += dt

    handle_events()
    if running:
        update_player()
        update_sprites(dt)
        update_timers()
        render_frame()

    frame = SDL_GetTicks() - now
    if frame < 16: SDL_Delay(16 - frame)
```

Properties:

- **Capped delta** prevents huge jumps after a pause or a debugger break.
- **Events first** so input is applied before physics.
- **Render last** so the frame reflects the current state.
- **~60 FPS target** through the 16 ms delay; VSync also constrains presentation.

---

## 4. Rendering order

`ft_render_frame` in `src/engine/render_frame.c`:

```text
SDL_LockTexture
  pixels = raw
  pitch  = pitch_bytes / 4
  horizon = pitch + bob + shake, clamped

  ft_render_floor_ceiling
  ft_render_walls          -> fills z_buffer
  ft_render_sprites        -> z-tests against z_buffer
  ft_render_weapon
  ft_render_hud
  ft_render_minimap        if enabled
  ft_render_overlay

SDL_UnlockTexture
SDL_RenderClear
SDL_RenderCopy
SDL_RenderPresent
```

### Why this order?

1. Floor/ceiling can be overwritten by walls, so they go first.
2. Walls must fill `z_buffer` before sprites are drawn.
3. Weapon, HUD, minimap and overlay are 2D UI and should cover everything.
4. Only one texture upload per frame.

### The horizon

`ft_horizon()` combines:

- `RENDER_HEIGHT / 2`;
- `player.pitch` (currently 0; available for future vertical look);
- `sin(bob_phase) * 3 * bob_amount`;
- shake offset while `shake_timer > 0`.

It is clamped to `[64, RENDER_HEIGHT - 64]` so floor and ceiling always have space.

---

## 5. Raycasting modules

| File | Responsibility |
| --- | --- |
| `ray_init.c` | camera plane, ray direction, delta distances, step and side distances |
| `ray_dda.c` | loop that advances to the next grid line and stops on a wall |
| `ray_line.c` | perpendicular distance, line height, draw range, line-of-sight sampling |
| `raycast.c` | wall character test, cell test, collision radius test |
| `render_walls.c` | texture selection, wall x coordinate, textured wall column |
| `render_floor.c` | floor/ceiling row casting and shading |

### `t_ray`

```c
typedef struct s_ray
{
    double  cam_x;
    double  ray_dir_x, ray_dir_y;
    int     map_x, map_y;
    double  side_dist_x, side_dist_y;
    double  delta_dist_x, delta_dist_y;
    int     step_x, step_y;
    int     hit;
    int     side;
    double  perp_wall_dist;
    int     line_height;
    int     draw_start, draw_end;
} t_ray;
```

One `t_ray` is reused for all 640 columns; no allocation per column.

---

## 6. Texture selection

`ft_wall_tex()` in `src/engine/render_walls.c`:

```text
theme = engine->theme
if room_textures && texmap:
    theme = texmap[map_y][map_x] % THEME_COUNT

if cell == '4':
    variant = 2
else:
    variant = abs((map_x * 7 + map_y * 13) % WALL_VARIANTS)

index = theme * WALL_VARIANTS + variant
```

Texture arrays in `t_engine`:

```c
t_texture walls[18];       /* 6 themes * 3 variants */
t_texture floors[6];
t_texture ceilings[6];
t_texture sprites[SPR_COUNT];
t_texture weapon[2];
```

All textures are `64x64` and generated once at startup. `ft_free_textures()` frees them
on cleanup.

---

## 7. Sprite lifecycle

```text
spawn (load / reset)
    ft_spawn_sprites
        scan every walkable cell (not 'E')
        skip cells too close to the player
        skip occupied cells
        random roll -> enemy / barrel / lamp / health / ammo / armor
    ft_spawn_exit
        scan for 'E' -> SPR_EXIT

update (each frame)
    ft_update_sprites
        pickups: if player within 0.6 cells -> ft_apply_pickup
        enemies: if within 14 cells and line of sight -> chase or attack

render
    ft_sort_sprites
        collect active sprites, compute squared distance
        insertion sort far -> near
    ft_render_sprites
        project each sprite into camera space
        z-test per column against z_buffer
        blend texels with alpha > threshold
        tint white while hurt_timer > 0

combat
    ft_shoot
        read current weapon stats (damage, pellets, spread, cooldown, range)
        consume ammo, set muzzle/shake timers
        for each pellet: closest enemy in cone with LOS
        subtract weapon damage, deactivate at <= 0
        add enemy-type score (100 / 160 / 260)
```

`t_sprite` stores world position, type, texture, health, value, active flag, animation
phase, attack cooldown, hurt timer and squared distance.

---

## 8. Dungeon generator internals

### 8.1 Types

```c
typedef struct s_room
{
    int x, y;        /* top-left corner in grid cells */
    int w, h;        /* size in cells                 */
    int cx, cy;      /* centre, cached                */
    int theme;       /* 0..5                          */
    int hidden;      /* 1 if hidden                   */
    int shape;       /* 0 rect, 1 ellipse, 2 cross    */
} t_room;

typedef struct s_dungeon
{
    t_maze *map;
    t_room  rooms[MAX_ROOMS];   /* 96 */
    int     count;
    int     target;
    int     hidden_target;
    int     corridor_width;
} t_dungeon;
```

The dungeon state lives on the stack in `dungeon_generate()`; only the grid and `texmap`
survive into `t_maze`.

### 8.2 Placement

`dungeon_place_rooms`:

```text
total = target + hidden_target
count = 0
tries = 0

while count < total && tries < total * 60:
    random room size and position
    hidden = (count >= target)
    if no overlap with existing rooms (1-cell margin):
        carve room shape into grid
        store room
        count++
    tries++
```

The bounded attempt count prevents infinite loops when the map is too small.

### 8.3 Shapes

`room_inside` decides whether a cell belongs to the room:

- **rectangle**: always true;
- **ellipse**: `(x-cx)^2 * h^2 + (y-cy)^2 * w^2 <= w^2 * h^2 / 4`;
- **cross**: `abs(x-cx) < w/4 || abs(y-cy) < h/4`.

This is a cheap way to vary silhouettes without storing per-cell masks.

### 8.4 Corridors

`carve_l` connects two room centres with two straight segments. The order is random,
giving both `└` and `┐` shapes. `corridor_width` controls whether a second parallel
cell is carved.

`connect_main`:

```text
for i in 1..count-1:
    width = (hidden[i] || complexity <= 1) ? 1 : 2
    hidden[i] ? connect(room 0, room i) : connect(room i-1, room i)
```

This guarantees connectivity:

- every normal room is linked to its predecessor;
- every hidden room is linked directly to room 0;
- the chain starts at room 0, so all rooms are reachable.

`dungeon_connect` then adds extra random connections only when
`map->is_perfect == false` (the `--imperfect` flag).

### 8.5 Entry and exit

`dungeon_place_exit`:

1. entry = centre of room 0;
2. exit = centre of the room with maximum squared distance from the entry;
3. convert both to world coordinates.

`ft_validate_exit` then writes `'E'` at the exit cell, or picks a random walkable cell
if the exit is out of bounds or blocked.

### 8.6 Themes

`dungeon_apply_themes` paints each room's theme into `texmap` over the room box plus a
one-cell border. Walls render with the theme of the cell they occupy. Floors and
ceilings always use `engine->theme` (F1–F6).

---

## 9. Configuration flow

```text
argv
  |
  v
ft_load_map
  |-- argc < 2 --> ft_default_map
  |-- else ------> open(argv[1]) -> ft_parse_map
                        |
                        v
                   ft_assign_maze_value (per line)
                        |
                        v
                   ft_set_maze_val
                     |-- ft_set_geometry  (Width, Height, entry/exit)
                     |-- ft_set_dungeon   (Seed, Rooms, Hidden, Complexity,
                                           RoomTextures)
  |
  v
ft_map_config        reject 0, validate explicit entry/exit ranges
ft_apply_mode        --imperfect
srand
maze_generator
```

Unknown keys return `0`, which aborts parsing and the program exits with status `1`.
Malformed lines with no value are ignored.

---

## 10. Memory ownership

| Allocation | Owner | Freed by |
| --- | --- | --- |
| `grid[y]`, `grid` | `t_maze` | `free_grid` in `ft_cleanup_game` |
| `texmap[y]`, `texmap` | `t_maze` | `free_texmap` in `ft_cleanup_game` |
| wall/floor/ceiling/sprite/weapon textures | `t_engine` | `ft_free_textures` in `ft_destroy_engine` |
| streaming texture, renderer, window | `t_engine` | `ft_destroy_engine` |
| BMP file buffer | `ft_load_bmp` local | `free(data)` before return |
| config split tokens | `ft_assign_maze_value` local | `ft_free_all` |
| config line | `ft_parse_map` local | `free(str)` |

Rules:

- `maze_generator` leaves `grid` and `texmap` allocated on success.
- If `alloc_texmap` fails, `maze_generator` returns `0`; cleanup still handles a
  partially allocated map safely (`free_texmap` checks each row).
- `ft_destroy_engine` is safe even if SDL initialization failed halfway because every
  pointer is zero-initialized by the initial `memset`.

---

## 11. Event handling

`ft_handle_events` in `src/events/event.c`:

```text
SDL_QUIT              -> running = 0
SDL_KEYDOWN           -> ft_handle_key
SDL_MOUSEMOTION       -> ft_handle_mouse (only if mouse_look)
```

`ft_handle_key`:

| Key | Action |
| --- | --- |
| `Esc` | open / close the pause menu |
| `F1`–`F6` | global theme + message |
| `G` | toggle global / per-room walls |
| `1`–`3` | select pistol / shotgun / SMG |
| `M` | toggle minimap |
| `Space` | shoot |
| `R` | reset game |
| `Tab` | toggle mouse look |

While the menu is open, keys are routed to `ft_menu_key()` instead of `ft_game_key()`,
and the game loop skips player and sprite updates.

Movement is polled every frame with `SDL_GetKeyboardState`, which is the right model for
continuous input. Discrete actions use events.

---

## 12. Adding a feature

### New wall theme

1. Add a generator in `wall_*.c` using `ft_fill_texture` and `ft_noise2`.
2. Increase `THEME_COUNT` in `raycaster.h`.
3. Update `ft_theme_name`.
4. Generate 3 variants in `ft_generate_walls`.
5. Add matching floor/ceiling textures in `floor_gen.c`.
6. Add the tint, accent and ambient entry to `g_palette` in `theme_palette.c`.
7. Update the F-key mapping in `event.c`.
8. Optionally add a preset in `src/menu/menu_map.c`.

### New sprite type

1. Add an enum value in `t_sprite_type` and `SPR_COUNT`.
2. Generate its texture in `ft_generate_sprites`.
3. Add spawn probability in `ft_spawn_pick`.
4. Add update behaviour in `ft_update_one`.
5. Add scale in `ft_sprite_scale`.
6. Add texture selection/animation in `ft_sprite_texture`.

### New config key

1. Add a field to `t_maze`.
2. Initialize it in `ft_init_maze_struct`.
3. Parse it in `ft_set_dungeon` or `ft_set_geometry`.
4. Validate it in `ft_map_config` or clamp it in the generator.
5. Document it in `README.md` and `docs/usage.md`.

### New dungeon shape

1. Add a branch to `room_inside`.
2. Extend the modulo in `room_random` from `% 3` to `% 4`.
3. Test that the shape still fits its box and remains connected to corridors.

---

## 13. Invariants

These should remain true when modifying the code:

- `map->width` and `map->height` are odd and at least 9.
- The outer border of the grid is always wall.
- The player spawn is inside a walkable cell.
- `entry_*` / `exit_*` are in world coordinates, not grid coordinates.
- `texmap[y][x]` is in `[0, THEME_COUNT)`.
- `z_buffer[x]` is written for every column before sprites are drawn.
- Every sprite texture is `64x64`.
- `sprite_count <= MAX_SPRITES`.
- The frame delta never exceeds `0.05 s`.
- Every allocated grid/texture is freed exactly once on exit.

---

## 14. Module dependency rules

```text
main.c          -> raycaster.h
game.c          -> raycaster.h
parsing/*       -> raycaster.h (t_maze) + libft
maze/*          -> maze.h + libft
player/*        -> raycaster.h
events/*        -> raycaster.h
engine/*        -> raycaster.h
libft/*         -> libft.h
```

- `maze` does not depend on SDL or the engine.
- `engine` may read the map but never generates it.
- `parsing` only fills `t_maze`; it does not allocate the grid.
- `player` owns movement and exit checks, not rendering.
- `events` owns input and the loop, not physics or drawing.

This separation makes it possible to unit-test the dungeon generator without SDL (as
done with the seed hash harness) and to swap the renderer without touching generation.
