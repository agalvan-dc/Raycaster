<div align="center">

# RAYCASTER

### A pseudo-3D engine written in pure C with SDL2

*Raycasting, procedural textures, billboard sprites and seeded dungeon generation —<br>
built from scratch with the 42 Norminette breathing down its neck.*

[![Language](https://img.shields.io/badge/language-C-blue?style=for-the-badge&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Library](https://img.shields.io/badge/library-SDL2-green?style=for-the-badge&logo=simpleicons&logoColor=white)](https://www.libsdl.org/)
[![Norm](https://img.shields.io/badge/norminette-100%25-brightgreen?style=for-the-badge)](https://github.com/42School/norminette)
[![42](https://img.shields.io/badge/42-Madrid-black?style=for-the-badge)](https://42madrid.com/)

```text
██████╗  █████╗ ██╗   ██╗ ██████╗  █████╗ ███████╗████████╗███████╗██████╗
██╔══██╗██╔══██╗╚██╗ ██╔╝██╔════╝ ██╔══██╗██╔════╝╚══██╔══╝██╔════╝██╔══██╗
██████╔╝███████║ ╚████╔╝ ██║      ███████║███████╗   ██║   █████╗  ██████╔╝
██╔══██╗██╔══██║  ╚██╔╝  ██║      ██╔══██║╚════██║   ██║   ██╔══╝  ██╔══██╗
██║  ██║██║  ██║   ██║   ╚██████╗ ██║  ██║███████║   ██║   ███████╗██║  ██║
╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝╚══════╝   ╚═╝   ╚══════╝╚═╝  ╚═╝
```

</div>

---

## Table of Contents

- [About](#about)
- [Features](#features)
- [Quick Start](#quick-start)
- [Controls](#controls)
- [Configuration Files](#configuration-files)
- [Seeded Dungeon Generation](#seeded-dungeon-generation)
- [Themes, Enemies & Weapons](#themes-enemies--weapons)
- [Raycasting, Step by Step](#raycasting-step-by-step)
- [Rendering Pipeline](#rendering-pipeline)
- [Game Flow](#game-flow)
- [Project Architecture](#project-architecture)
- [Norminette & Build Constraints](#norminette--build-constraints)
- [Testing & Reproducibility](#testing--reproducibility)
- [Documentation](#documentation)
- [Credits](#credits)

---

## About

**Raycaster** turns a 2D grid into a first-person world. There are no polygons, no
meshes and no GPU shaders: for every one of the 640 vertical columns of the internal
framebuffer, a ray is cast through the dungeon. When it hits a wall, the engine draws a
textured vertical strip whose height is inversely proportional to the distance.

Everything else is built on top of that single idea:

- a **DDA grid traversal** that walks from cell boundary to cell boundary;
- a **z-buffer** so sprites can hide behind walls;
- **floor and ceiling casting** so the camera can look up and down without breaking;
- **procedural textures** generated at startup from noise functions, tinted per theme;
- a **seeded dungeon generator** with rooms, corridors, hidden chambers and per-room
  wall themes;
- a small gameplay layer with three enemy types, three weapons, pickups, a minimap,
  a paused configuration menu and a win state.

The project is written in C with SDL2 for window creation, input and presentation. The
rendering target is an internal `640x360` RGBA texture that is scaled to a `1280x720`
window, which keeps the raycasting cost low while still looking sharp.

> **Design goal:** keep every file small enough for the 42 Norminette, while still
> shipping a complete, playable engine and a real procedural dungeon generator.

---

## Features

| Area | What it does |
| --- | --- |
| **Raycasting** | One DDA ray per screen column, perpendicular distance, textured wall strips |
| **Camera** | Direction + camera-plane vectors, mouse look, pitch via horizon offset, head bob and screen shake |
| **Floor / ceiling** | Full per-row floor and ceiling casting with distance shading |
| **Textures** | 18 procedural wall textures (6 themes x 3 variants), 6 floors, 6 ceilings, optional `stone.bmp` |
| **Themes** | `F1`–`F6`: BACKROOMS, OFFICE, POOL, GARAGE, MALL, INDUSTRIAL |
| **Theme palette** | Global colour tinting plus a per-theme ambient light layer on every frame |
| **Per-room textures** | Each room stores a theme in `texmap`; `G` switches between global and room walls |
| **Sprites** | Billboarding with depth test, transparency, distance shading and per-type scale |
| **Enemies** | Three stat-driven types: LURKER, SMILER and BRUTE |
| **Weapons** | Pistol, shotgun and SMG with their own damage, spread, pellets, fire rate and range |
| **Menu** | Paused in-game menu to resume, load map presets, edit generation options and pick a weapon |
| **Entities** | Barrels, lamps, health, ammo, armor, enemies, exit portal |
| **Combat** | Hitscan shooting, enemy chase + melee, armor absorption, score, ammo |
| **Dungeon** | Rooms of variable size and shape, L-corridors, hidden rooms, entry and exit |
| **Seed** | Optional `Seed n` gives a fully reproducible dungeon |
| **HUD** | HP / armor / ammo / score bars, active theme and weapon, messages, crosshair, minimap |
| **Performance** | Low internal resolution, O(W) DDA, z-buffered sprites, capped frame delta |
| **Quality** | `-Wall -Wextra -Werror`, 100% Norminette, no external assets required |

---

## Quick Start

### Dependencies

- A C compiler (`cc`, `gcc` or `clang`)
- SDL2 development files
- `make`

Linux packages:

```bash
# Debian / Ubuntu
sudo apt install build-essential libsdl2-dev

# Fedora / RHEL
sudo dnf install gcc make SDL2-devel

# Arch
sudo pacman -S base-devel sdl2
```

macOS (Homebrew):

```bash
brew install sdl2
```

The Makefile also ships an `install` target that tries to detect the package manager:

```bash
make install
```

### Build

```bash
make          # build
make re       # full rebuild
make clean    # remove object files
make fclean   # remove objects and binary
```

The binary is produced at the repository root:

```bash
./raycaster
```

### Run

```bash
# 1. Built-in default dungeon (random every run)
./raycaster

# 2. Explicit configuration
./raycaster config_default.txt

# 3. Reproducible dungeon
./raycaster config_seed.txt

# 4. More loops between rooms (imperfect maze)
./raycaster config_seed.txt --imperfect
```

The program accepts at most two arguments: an optional configuration file and the
optional `--imperfect` flag. With no arguments it uses an internal default
configuration: automatic map size, 14 rooms, complexity 2, 2 hidden rooms and
per-room textures enabled.

> **Note:** the six real-world themes are fully procedural, so no external assets are
> required. A legacy `stone.bmp` loader remains in the engine but is not part of the
> default theme set.

---

## Controls

| Action | Key / Input |
| --- | --- |
| Move forward | `W` or `↑` |
| Move backward | `S` or `↓` |
| Strafe left | `A` |
| Strafe right | `D` |
| Rotate left / right | `←` / `→` |
| Run | `Left Shift` |
| Look around | Mouse movement (toggle with `Tab`) |
| Shoot | `Space` |
| Switch weapon | `1` pistol, `2` shotgun, `3` SMG |
| Restart after win / death | `R` |
| Toggle minimap | `M` |
| Change global theme | `F1` … `F6` |
| Toggle global / room walls | `G` |
| Open / close pause menu | `Esc` |
| Quit | close the window or use the menu |

The crosshair in the centre is the aim point. Shots are hitscan rays: they only hit
enemies inside a narrow forward cone with a clear line of sight. Enemies wake up when
they see the player, chase within 14 tiles and attack in melee range.

### Pause menu

`Esc` opens a menu that pauses movement and sprite AI while the world keeps rendering.

- `↑` / `↓` or `W` / `S`: move the cursor.
- `←` / `→` or `A` / `D`: change the selected value on the **Configure** page.
- `Enter` / `Space`: activate the selected entry.
- `Esc` / `Backspace`: go back one page, or close the menu from the main page.

| Page | What it does |
| --- | --- |
| **Resume** | Closes the menu and returns to the game |
| **Map Select** | Loads a themed preset (see below) or a fresh random dungeon |
| **Configure** | Edits width, height, rooms, hidden rooms, complexity, theme, per-room walls and seed |
| **Weapons** | Selects the active weapon and shows its damage / pellet count |
| **Quit** | Ends the program cleanly |

### Map presets

| Preset | Size | Rooms | Hidden | Complexity | Theme |
| --- | --- | --- | --- | --- | --- |
| BACKROOMS | 33 x 25 | 12 | 2 | 2 | BACKROOMS |
| OFFICE | 41 x 29 | 16 | 2 | 2 | OFFICE |
| POOLROOMS | 37 x 27 | 13 | 3 | 1 | POOL |
| PARKING | 49 x 31 | 18 | 2 | 2 | GARAGE |
| MALL | 45 x 31 | 20 | 3 | 2 | MALL |
| INDUSTRIAL | 51 x 33 | 18 | 3 | 3 | INDUSTRIAL |
| RANDOM | automatic | automatic | 2 | 2 | BACKROOMS |

---

## Configuration Files

A configuration file is a plain-text list of `Key Value` pairs. Lines starting with
`#` are comments. Values are separated by spaces.

```txt
# config_seed.txt
Width 49
Height 33
Seed 424242
Complexity 3
Rooms 18
RoomTextures 1
Hidden 3
```

### Supported keys

| Key | Type | Default (config) | Description |
| --- | --- | --- | --- |
| `Width` | int | `-1` (auto) | Map width. Negative or omitted = automatic; `0` is invalid. Forced to an odd number. |
| `Height` | int | `-1` (auto) | Map height. Same rules as `Width`. |
| `Seed` | uint | none | Fixes `srand()`. The same seed + same options = the same dungeon. |
| `Rooms` | int | `0` (auto) | Normal rooms. `<= 0` derives a count from the map area; clamped to `[4, 84]`. |
| `Hidden` | int | `2` | Extra hidden rooms, connected to room 0. Clamped to `[0, 8]`. |
| `Complexity` | int | `2` | `> 1` uses 2-cell-wide main corridors; also scales extra loops in `--imperfect` mode. |
| `RoomTextures` | 0 / 1 | `0` | Enables per-room wall themes through the `texmap`. |
| `entry_x`, `entry_y` | float | `0` | Accepted for compatibility and validated, but the dungeon generator replaces the entry with the centre of room 0. |
| `exit_x`, `exit_y` | float | `0` | Accepted for compatibility, then replaced by the centre of the farthest room. |

### Defaults

- **No arguments:** built-in defaults with `RoomTextures 1`, 14 rooms, 2 hidden rooms.
- **Config file with omitted keys:** `ft_init_maze_struct()` defaults apply —
  automatic size, automatic room count, `RoomTextures 0`, complexity 2, 2 hidden rooms.

### Validation rules

- `Width` or `Height` equal to `0` is rejected.
- Explicit `Width` or `Height` values below `9` are rejected (the generator needs room
  for a border and at least one room).
- `argc > 3` is rejected.
- An unknown key makes parsing fail and the program exits with status `1`.
- Even dimensions are bumped to the next odd number so the grid keeps a closed border.
- `entry_*` / `exit_*` are range-checked against the map rectangle when explicitly set.

The repository includes three ready-to-run examples:

| File | Purpose |
| --- | --- |
| `config.txt` | Classic explicit map geometry (no seed, so the dungeon differs each run) |
| `config_default.txt` | Default-style dungeon with per-room textures |
| `config_seed.txt` | Fixed seed + larger dungeon for reproducible tests |

---

## Seeded Dungeon Generation

The dungeon is not a maze carved by a recursive backtracker. It is a **room-and-corridor
generator**, which produces more varied spaces and gives the theme system something
meaningful to paint.

```text
                 +--------------------------------------+
                 | 1. seed RNG                          |
                 |    Seed n  ->  srand(n)              |
                 |    no seed ->  srand(time ^ getpid)  |
                 +------------------+-------------------+
                                    |
                                    v
                 +------------------+-------------------+
                 | 2. auto-size if needed               |
                 |    width  = 31 .. 61 (odd)           |
                 |    height = 23 .. 47 (odd)           |
                 +------------------+-------------------+
                                    |
                                    v
                 +------------------+-------------------+
                 | 3. fill grid with walls              |
                 |    allocate texmap if enabled        |
                 +------------------+-------------------+
                                    |
                                    v
                 +------------------+-------------------+
                 | 4. place rooms                       |
                 |    random w/h, no overlap, 1 margin  |
                 |    shape: rectangle / ellipse / cross|
                 |    carve room cells to EMPTY         |
                 |    paint room theme into texmap      |
                 +------------------+-------------------+
                                    |
                                    v
                 +------------------+-------------------+
                 | 5. carve corridors                   |
                 |    room i <-> room i-1 (L shape)     |
                 |    hidden room <-> room 0            |
                 |    width 2 if Complexity > 1         |
                 |    + random loops if --imperfect     |
                 +------------------+-------------------+
                                    |
                                    v
                 +------------------+-------------------+
                 | 6. place entry and exit              |
                 |    entry = centre of room 0          |
                 |    exit  = centre of farthest room   |
                 |    write 'E', validate, fallback     |
                 +------------------+-------------------+
```

### Rooms

- Normal room count: `Rooms`, or `area / 320` when omitted, clamped to `[4, 84]`.
- Hidden room count: `Hidden`, clamped to `[0, 8]`.
- Maximum room size: `11 x 9`; minimum: `3 x 3`.
- Overlap test keeps a one-cell margin between rooms.
- Three shapes are chosen at random:
  - **rectangle** — every cell inside the box;
  - **ellipse** — an ellipse inscribed in the room box;
  - **cross** — two perpendicular arms.
- The generator tries up to `total * 60` placements before giving up, so a crowded map
  degrades gracefully instead of looping forever.

### Corridors

- Rooms are connected in placement order with L-shaped corridors.
- Each corridor is carved either horizontal-then-vertical or vertical-then-horizontal.
- Hidden rooms are always connected to **room 0** with a narrow 1-cell corridor.
- With `Complexity > 1`, normal rooms use 2-cell-wide main corridors.
- In `--imperfect` mode, extra random room pairs are connected, creating loops and
  alternative routes. Without the flag, the layout is kept loop-free by design.

### Entry and exit

The entry is the centre of the first room. The exit is the centre of the room farthest
from the entry (Euclidean distance between room centres). Both are converted from grid
coordinates to world coordinates:

```c
world_x = grid_x - width / 2;
world_y = height / 2 - grid_y;
```

`ft_validate_exit()` writes `'E'` into the exit cell and falls back to a random walkable
cell if the target is somehow blocked.

### Per-room textures

When `RoomTextures 1` is set and `texmap` was allocated, every room paints its randomly
chosen theme over the room box **including a one-cell border**. Wall rendering then does:

```c
if (!engine->force_theme && engine->map->room_textures && engine->map->texmap)
    theme = engine->map->texmap[ray->map_y][ray->map_x] % THEME_COUNT;
```

Walls between two rooms keep the theme of whichever room painted the border last.
`F1`–`F6` set the global theme and force it on every wall; `G` toggles between that
global look and the per-room themes. Floors and ceilings always follow the global
`engine->theme`, and each theme also applies a colour tint and an ambient light layer.

---

## Themes, Enemies & Weapons

### Themes

Six global themes drive wall, floor and ceiling tinting as well as the per-frame
ambient colour. They are selected with `F1`–`F6`, from the **Configure** menu page or
by loading a map preset.

| Key | Theme | Look |
| --- | --- | --- |
| `F1` | BACKROOMS | Yellow wallpaper, damp carpet, buzzing fluorescent haze |
| `F2` | OFFICE | Cold grey panels, drop-ceiling tiles, blue-white light |
| `F3` | POOL | Cyan tiles and water, bright humid atmosphere |
| `F4` | GARAGE | Stained concrete, oil marks, warm sodium light |
| `F5` | MALL | Polished checkerboard floors, warm shop lighting |
| `F6` | INDUSTRIAL | Rusted metal, riveted plates, orange furnace glow |

Each theme provides three wall variants and its own floor and ceiling textures. The
generated pixels are tinted through a per-theme multiplier, and
`ft_render_atmosphere()` adds a translucent colour wash so every area has a distinct
mood.

### Enemies

| Enemy | HP | Damage | Speed | Reach | Scale | Score |
| --- | --- | --- | --- | --- | --- | --- |
| LURKER | 55 | 6 | 1.35 | 1.10 | 1.00 | 100 |
| SMILER | 90 | 9 | 0.95 | 1.30 | 1.05 | 160 |
| BRUTE | 180 | 15 | 0.65 | 1.55 | 1.35 | 260 |

Enemies wander the map, wake up when they have line of sight within 14 tiles and chase
the player. Each type has its own billboard sprite, speed, melee range, attack cooldown
and score. Spawns are weighted: roughly 55% Lurkers, 30% Smilers and 15% Brutes.

### Weapons

| Weapon | Key | Damage | Pellets | Spread | Cooldown | Range | Ammo |
| --- | --- | --- | --- | --- | --- | --- | --- |
| PISTOL | `1` | 32 | 1 | 0.006 | 0.30 s | 14 | 1 |
| SHOTGUN | `2` | 16 | 6 | 0.110 | 0.85 s | 8 | 1 |
| SMG | `3` | 11 | 1 | 0.030 | 0.09 s | 11 | 1 |

Weapons are hitscan: each pellet searches for the closest enemy inside a forward cone
with a clear line of sight. The shotgun trades range for six pellets, while the SMG
fires quickly for lower damage per shot. The current weapon is shown in the HUD and can
be changed with `1`–`3` or from the **Weapons** menu page.

---

## Raycasting, Step by Step

The engine follows the classic Lode Vandevenne raycasting model.

### 1. Camera plane and ray direction

The player has a position `P`, a normalized direction `D` and a camera plane `C`
perpendicular to `D`. For screen column `x`:

```text
camera_x = 2 * x / WIDTH - 1
ray_x    = D.x + C.x * camera_x
ray_y    = D.y + C.y * camera_x
```

With `FOV_PLANE = 0.72`, the horizontal field of view is:

```text
FOV = 2 * atan(0.72) ~= 71.5 degrees
```

### 2. DDA traversal

Instead of stepping by a fixed small amount, DDA jumps directly from one grid line to
the next:

```text
delta_x = |1 / ray_x|
delta_y = |1 / ray_y|

side_dist_x = distance to the next vertical grid line
side_dist_y = distance to the next horizontal grid line
```

At each iteration the engine advances whichever side distance is smaller, then checks
the new cell. A cell is a wall when it contains `#` or `4` (the 42 block). The loop also
stops if the ray leaves the map.

### 3. Perpendicular distance

Using the Euclidean distance would create a fisheye effect. The engine uses the
perpendicular distance to the camera plane instead:

```text
if side == 0:  perp = side_dist_x - delta_x
else:          perp = side_dist_y - delta_y
```

The wall height is then:

```text
line_height = RENDER_HEIGHT / perp
```

and the strip is centred on the horizon:

```text
draw_start = horizon - line_height / 2
draw_end   = horizon + line_height / 2
```

This is why walking toward a wall makes it grow smoothly instead of bending.

### 4. Texture coordinates

The exact hit position along the wall is:

```text
if side == 0:  wall_x = pos_y + perp * ray_y
else:          wall_x = pos_x + perp * ray_x

wall_x -= floor(wall_x)          // fractional part in [0, 1)
tex_x   = wall_x * texture_width
```

The coordinate is mirrored for some wall orientations so textures are not flipped. The
vertical texture coordinate advances by:

```text
step    = texture_height / line_height
tex_pos = (draw_start - strip_start) * step
```

and is masked with `TEX_SIZE - 1` because every texture is a power-of-two 64x64 image.

### 5. Floor and ceiling casting

For each row below the horizon, the distance to that floor row is:

```text
row_distance = (0.5 * RENDER_HEIGHT) / (y - horizon)
```

The world position of the leftmost pixel of the row is:

```text
floor_x = pos_x + row_distance * ray_dir_left_x
floor_y = pos_y + row_distance * ray_dir_left_y
```

and the step between adjacent pixels is:

```text
step_x = row_distance * (ray_dir_right_x - ray_dir_left_x) / WIDTH
step_y = row_distance * (ray_dir_right_y - ray_dir_left_y) / WIDTH
```

The same routine is reused for the ceiling by walking upward from the horizon and using
the mirrored row index. This is why the floor and ceiling stay textured even when the
player looks up or down.

### 6. Sprite billboarding

Sprites are transformed into camera space with the inverse camera matrix:

```text
inv_det = 1 / (plane_x * dir_y - dir_x * plane_y)

tx = inv_det * ( dir_y * (sprite_x - pos_x) - dir_x * (sprite_y - pos_y))
ty = inv_det * (-plane_y * (sprite_x - pos_x) + plane_x * (sprite_y - pos_y))
```

`ty` is the depth in front of the camera. The screen column is:

```text
screen_x = (WIDTH / 2) * (1 + tx / ty)
```

The sprite is then drawn column by column, but only if its depth is smaller than the
wall depth stored in `z_buffer[x]`. That single comparison gives correct occlusion
without sorting geometry.

---

## Rendering Pipeline

```text
             +--------------------------------------------------+
             |                  SDL2 window                     |
             |                    1280 x 720                    |
             +------------------------^-------------------------+
                                      | SDL_RenderCopy (scale)
             +------------------------+-------------------------+
             |          streaming texture 640 x 360             |
             |          SDL_PIXELFORMAT_RGBA8888                |
             +------------------------^-------------------------+
                                      |
   +------------------+---------------+------------------+
   |                  |                                  |
   v                  v                                  v
floor/ceiling      wall DDA columns                 sprite billboards
per-row cast       depth -> z_buffer[x]            sorted far -> near
distance shade     texture + side shade            z-tested per column
   |                  |                                  |
   +------------------+---------------+------------------+
                                      |
                                      v
                         weapon + HUD + minimap + overlay
                                      |
                                      v
                              SDL_RenderPresent
```

Frame order in `ft_render_frame()`:

1. Lock the streaming texture and compute the horizon (pitch + bob + shake).
2. Paint floor and ceiling.
3. Cast one ray per column, write wall depth into `z_buffer`, draw wall strips.
4. Sort sprites by distance and draw them with z-testing.
5. Draw the weapon with bob and muzzle flash.
6. Draw HUD text, bars, crosshair, minimap and overlays.
7. Unlock, clear, copy to the renderer and present.

The same order as a flowchart:

```mermaid
flowchart LR
    A["Lock streaming texture<br/>compute horizon"] --> B["Floor & ceiling casting"]
    B --> C["Wall DDA per column<br/>write z_buffer"]
    C --> D["Sort sprites<br/>far to near"]
    D --> E["Sprite billboards<br/>z-test per column"]
    E --> F["Theme ambient wash"]
    F --> G["Weapon + muzzle flash"]
    G --> H["HUD + minimap"]
    H --> I["Win / death overlay"]
    I --> J["Pause menu panel<br/>if open"]
    J --> K["Unlock texture<br/>SDL_RenderPresent"]
```

The frame delta is capped at `0.05 s`; the loop sleeps until roughly 16 ms have elapsed,
keeping the simulation stable on slow frames and avoiding a busy loop.

---

## Game Flow

### Startup and main loop

```mermaid
flowchart TD
    A(["Start"]) --> B["ft_run"]
    B --> C["ft_init_game"]
    C --> D{"Config file<br/>passed?"}
    D -->|Yes| E["ft_parse_map"]
    D -->|No| F["ft_default_map"]
    E --> G["ft_map_config<br/>ft_apply_mode"]
    F --> G
    G --> H["srand + maze_generator"]
    H --> I["ft_init_engine<br/>generate textures"]
    I --> J["Spawn sprites<br/>init pause menu"]
    J --> K["ft_game_loop"]
    K --> L["ft_handle_events"]
    L --> M{"Menu open?"}
    M -->|Yes| N["ft_menu_key<br/>render paused frame"]
    M -->|No| O["Update player<br/>sprites and timers"]
    O --> P["ft_render_frame"]
    N --> P
    P --> Q["SDL_RenderPresent"]
    Q --> R{"engine.running?"}
    R -->|Yes| K
    R -->|No| S["ft_cleanup_game"]
    S --> T(["Exit"])
```

### Pause menu navigation

```mermaid
flowchart TD
    G["Gameplay"] -->|Esc| MAIN["Main menu"]
    MAIN --> RESUME["Resume"]
    MAIN --> MAPS["Map Select"]
    MAIN --> CONFIG["Configure"]
    MAIN --> WEAPONS["Weapons"]
    MAIN --> QUIT["Quit"]
    MAPS --> LOAD["Load preset<br/>rebuild dungeon"]
    CONFIG --> APPLY["Apply settings<br/>rebuild dungeon"]
    LOAD --> G
    APPLY --> G
    WEAPONS --> G
    RESUME --> G
    QUIT --> EXIT(["Exit program"])
```

`Esc` or `Backspace` returns from a sub-page to the main menu; from the main menu it
closes the pause and resumes gameplay.

---

## Project Architecture

```text
.
├── main.c                     entry point
├── raycaster.h                engine structs, constants, prototypes
├── Makefile                   build, clean, install
├── config.txt                 classic explicit config
├── config_default.txt         default dungeon config
├── config_seed.txt            reproducible seeded config
├── src/
│   ├── libft/                 local C library (strings, split, printf, GNL...)
│   ├── game/
│   │   └── game.c             init, map loading, mode, cleanup
│   ├── parsing/
│   │   ├── parsing.c          config reader, comments, validation
│   │   ├── parsing_keys.c     geometry and dungeon keys
│   │   └── default.c          built-in default configuration
│   ├── player/
│   │   ├── player_init.c      spawn, reset, exit validation
│   │   ├── player_reset.c     stats and restart
│   │   └── player_update.c    movement, collision, bob, pickups
│   ├── events/
│   │   ├── event.c            keyboard, mouse, themes, weapons, menu routing
│   │   └── event_loop.c       fixed-step loop, pause handling and timers
│   ├── menu/
│   │   ├── menu.c             init, open/close/toggle
│   │   ├── menu_input.c       cursor navigation and key routing
│   │   ├── menu_adjust.c      value editing on the configure page
│   │   ├── menu_action.c      page actions and weapon selection
│   │   ├── menu_config.c      configure page rendering
│   │   ├── menu_map.c         map presets and regeneration
│   │   ├── menu_pages.c       main, map and weapon pages
│   │   ├── menu_render.c      panel, title and item drawing
│   │   ├── menu_seed.c        non-reproducible regeneration seed
│   │   └── presets.h          preset table definition
│   ├── maze/
│   │   ├── maze.h             t_maze, t_room, t_dungeon
│   │   ├── maze.c             allocation, generation entry point
│   │   ├── dungeon.c          orchestration, auto-size, targets
│   │   ├── dungeon_rooms.c    placement, shapes, carving
│   │   ├── dungeon_corridors.c L-corridors and extra loops
│   │   ├── dungeon_exit.c     entry/exit room selection
│   │   ├── dungeon_theme.c    per-room texmap painting
│   │   └── legacy maze helpers (recursive backtracker, 42 block)
│   └── engine/
│       ├── engine.c           SDL init, destroy, texture cleanup
│       ├── theme_palette.c    per-theme tint, accent and ambient colours
│       ├── ray_init.c         camera plane, side distances
│       ├── ray_dda.c          grid traversal
│       ├── ray_line.c         perpendicular distance, line height, LOS
│       ├── raycast.c          wall tests, collision, cell queries
│       ├── render_frame.c     frame orchestration
│       ├── render_floor.c     floor/ceiling casting
│       ├── render_atmosphere.c per-theme ambient colour wash
│       ├── render_walls.c     wall texture selection and columns
│       ├── render_texture.c   textured blit with alpha
│       ├── render_weapon.c    weapon bob and muzzle
│       ├── sprite_*.c         spawn, sort, project, render, AI, combat, pickups
│       ├── enemy_stats.c      enemy roster and type helpers
│       ├── weapon_stats.c     weapon roster and helpers
│       ├── texture*.c         procedural textures, BMP loader
│       ├── floor_pixels2.c    carpet, pool, concrete, checker and metal pixels
│       ├── wall_*.c           18 wall variants across six themes
│       ├── hud.c              stats, bars, messages, crosshair
│       ├── minimap.c          top-down map and player marker
│       ├── overlay.c          win/death screen and hurt flash
│       └── font.c             5x5 bitmap font
```

### Key data structures

| Struct | Responsibility |
| --- | --- |
| `t_engine` | SDL objects, framebuffer, textures, player, map, sprites, timers |
| `t_player` | Position, direction, camera plane, stats, bob, hurt state |
| `t_maze` | Grid, dimensions, `texmap`, entry/exit, seed and dungeon options |
| `t_room` | Room box, centre, theme, shape and hidden flag |
| `t_dungeon` | Generator state: map pointer, room array, targets, corridor width |
| `t_ray` | Per-column DDA state, hit side, distance and draw range |
| `t_sprite` | World position, type, health, cooldown, distance |
| `t_enemy_stat` | Per-enemy health, damage, speed, reach, scale, cooldown and score |
| `t_weapon_stat` | Per-weapon damage, pellets, spread, cooldown, range and ammo cost |
| `t_menu` | Pause state, active page, cursor and pending map/weapon settings |
| `t_palette` | Per-theme colour multiplier, accent and ambient colour |
| `t_texture` | Width, height and RGBA pixel buffer |

Small helper structs (`t_rect`, `t_line`, `t_text`, `t_seg`, `t_aim`, `t_chase`,
`t_spriteview`, `t_floorctx`, `t_floorrow`, `t_wallcol`, `t_bmp`) keep function
signatures within the Norminette's four-argument limit.

---

## Norminette & Build Constraints

This is a 42-style project, so the code follows the school's rules:

| Rule | Status |
| --- | --- |
| Maximum 5 functions per `.c` file | enforced |
| Maximum 25 lines per function | enforced |
| Maximum 4 parameters per function | enforced |
| Maximum 5 local variables per function | enforced |
| One instruction per line | enforced |
| No `for`, `do`, `switch`, `goto` | enforced |
| No ternary operator | enforced |
| Declarations at the top, not initialized | enforced |
| Tabs for indentation, 80-column limit | enforced |
| Typedefs only in headers | enforced |
| 42 header on every file | enforced |
| `-Wall -Wextra -Werror -O2` | clean build |

Useful commands:

```bash
make re
norminette .
```

The codebase is split into small modules precisely so that no file exceeds the
five-function limit and no function exceeds 25 lines. When a function needs more state,
a context struct is introduced instead of adding parameters.

---

## Testing & Reproducibility

### Build and style

```bash
make re
norminette .
```

### Smoke test without a display

SDL can run headless with the dummy video driver:

```bash
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software timeout 2 ./raycaster
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software timeout 2 ./raycaster config_seed.txt
```

Exit code `124` means the process was still running when `timeout` killed it, which is
the expected result for a healthy game loop.

### Seed checks

A reproducible configuration must produce the same map every run:

```bash
./raycaster config_seed.txt
./raycaster config_seed.txt
```

Remove `Seed` (or use `config_default.txt`) and the dungeon changes between runs because
the RNG is seeded from `time(NULL) ^ getpid()`.

A quick way to compare maps is to hash the grid with a small test harness, or to run
the generator twice with the same seed and compare room geometry. The generator is
deterministic for a fixed seed and a fixed option set.

### What to test manually

- Movement into every wall direction; collision sliding should not stick.
- Mouse look on/off with `Tab`.
- `F1`–`F6` switch the global theme (walls, floors, ceilings and ambient colour);
  `G` toggles between global walls and per-room themes when `RoomTextures 1`.
- `Esc` opens the pause menu; movement stops while it is open and resumes on close.
- **Map Select** loads each preset and a fresh **RANDOM** dungeon.
- **Configure** edits size, rooms, hidden rooms, complexity, theme, room walls and seed.
- `1`–`3` switch between pistol, shotgun and SMG; the HUD and muzzle flash update.
- `M` toggles the minimap; the orange marker matches the player position.
- `Space` consumes ammo and can kill an enemy only with line of sight.
- Pickups update HP/armor/ammo and score.
- Walking onto `E` shows `YOU ESCAPED`; enemy death shows `YOU DIED`.
- `R` restarts after either end state.

---

## Documentation

Detailed material lives in `docs/`:

| Document | Contents |
| --- | --- |
| [`docs/tutorial.md`](docs/tutorial.md) | Lodev-style raycasting tutorial: vectors, DDA, walls, floor casting, sprites |
| [`docs/usage.md`](docs/usage.md) | Build, run, controls, configuration keys and examples |
| [`docs/technologies.md`](docs/technologies.md) | SDL2, C, procedural textures, math, tooling and constraints |
| [`docs/planning.md`](docs/planning.md) | Development phases, milestones and testing strategy |
| [`docs/architecture.md`](docs/architecture.md) | Module map, data flow, render order and dungeon internals |

---

## Credits

- **Raycasting theory:** [Lode Vandevenne's raycasting tutorial](https://lodev.org/cgtutor/raycasting.html)
- **Graphics / windowing:** [SDL2](https://www.libsdl.org/)
- **Inspiration:** Wolfenstein 3D and the 42 `cub3D` lineage
- **Author:** agalvan- — 42 Madrid

<div align="center">

*“The walls are flat, the sprites are billboards, and the dungeon is different every time.”*

</div>
