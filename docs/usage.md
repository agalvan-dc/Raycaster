# Usage Guide

This guide covers building, running, configuring and troubleshooting the raycaster.

---

## 1. Requirements

| Requirement | Notes |
| --- | --- |
| C compiler | `cc`, `gcc` or `clang` |
| SDL2 | Development headers and library |
| `make` | GNU Make |
| Math library | `-lm`, linked by the Makefile |

Install SDL2:

```bash
# Debian / Ubuntu
sudo apt update
sudo apt install build-essential libsdl2-dev

# Fedora / RHEL
sudo dnf install gcc make SDL2-devel

# Arch Linux
sudo pacman -S base-devel sdl2

# macOS
brew install sdl2
```

Or let the Makefile try:

```bash
make install
```

---

## 2. Build targets

```bash
make          # compile libft and the raycaster
make re       # fclean + all
make clean    # remove object files
make fclean   # remove object files and the binary
make install  # try to install SDL2 with the system package manager
```

The compiler flags are:

```text
-Wall -Wextra -Werror -O2
```

A successful build prints:

```text
✔ raycaster compilado con éxito!
```

and creates `./raycaster` at the repository root.

---

## 3. Running

```bash
./raycaster [config_file] [--imperfect]
```

| Invocation | Behaviour |
| --- | --- |
| `./raycaster` | Built-in default dungeon: automatic size, 14 rooms, complexity 2, 2 hidden rooms, per-room textures on, random seed |
| `./raycaster config.txt` | Explicit geometry from `config.txt`; no seed, so the dungeon changes each run |
| `./raycaster config_default.txt` | Default-style dungeon with per-room textures |
| `./raycaster config_seed.txt` | Fixed seed, larger dungeon, reproducible |
| `./raycaster config_seed.txt --imperfect` | Same seed and options, plus extra random loops between rooms |

Limits:

- At most one config file and one flag.
- `argc > 3` is rejected.
- Only the exact string `--imperfect` is recognised as the second argument; any other
  second argument is accepted but leaves the layout perfect.
- If the config file cannot be opened or parsed, the program exits with status `1`.

### Relative paths

The engine ships all six themes as fully procedural textures, so no external asset is
required. A legacy BMP loader still looks for:

```text
src/engine/stone.bmp
```

relative to the **current working directory**, but the default theme set does not use
it. Run from the repository root only if you are experimenting with that legacy asset.

---

## 4. Configuration format

A config file is a sequence of lines:

```text
Key Value
```

Rules:

- Lines beginning with `#` are comments.
- Blank lines are ignored.
- Keys and values must be separated by spaces.
- Unknown keys are rejected.
- A line without a value is ignored.
- The parser reads the file with `get_next_line`, so very large config files are fine.

### 4.1 Keys

| Key | Type | Default when omitted | Effect |
| --- | --- | --- | --- |
| `Width` | integer | `-1` (automatic) | Map width. `0` is invalid and explicit values must be at least `9`. Negative means auto. Even values are bumped to the next odd number. |
| `Height` | integer | `-1` (automatic) | Map height. Same rules. |
| `Seed` | unsigned integer | none | Calls `srand(seed)`. Same seed + same options = same dungeon. |
| `Rooms` | integer | `0` (automatic) | Number of normal rooms. `<= 0` uses `width * height / 320`, clamped to `[4, 84]`. |
| `Hidden` | integer | `2` | Number of hidden rooms, connected to room 0. Clamped to `[0, 8]`. |
| `Complexity` | integer | `2` | `> 1` gives 2-cell-wide main corridors; in `--imperfect` mode it also scales extra loops. |
| `RoomTextures` | `0` or `1` | `0` | Enables per-room wall themes via `texmap`. |
| `entry_x` | float | `0` | Parsed and range-checked, then overwritten by the room generator. |
| `entry_y` | float | `0` | Same. |
| `exit_x` | float | `0` | Parsed and range-checked, then overwritten by the room generator. |
| `exit_y` | float | `0` | Same. |

### 4.2 Automatic sizing

When `Width` or `Height` is negative (the default), `dungeon_auto_size()` chooses:

```text
width  = 31 + 2 * (rand() % 16)    // 31, 33, ..., 61
height = 23 + 2 * (rand() % 13)    // 23, 25, ..., 47
```

If both values come out equal, the width is increased by 2. The result is always odd.

### 4.3 Automatic room count

When `Rooms` is omitted or `<= 0`:

```text
rooms = width * height / 320
```

Then clamped:

```text
4 <= rooms <= 84
```

The upper limit leaves room for hidden rooms within `MAX_ROOMS` (96).

### 4.4 Seed behaviour

With `Seed`:

```c
srand((unsigned int)map->seed);
```

Without `Seed`:

```c
srand((unsigned int)(time(NULL) ^ getpid()));
```

The second form mixes the current time with the process ID, so two runs started in the
same second still produce different dungeons.

### 4.5 Per-room textures

`RoomTextures 1` makes the generator allocate a `texmap` with one integer per cell.
Every room paints its random theme over its box including the border. Wall rendering
then selects:

```text
theme = texmap[map_y][map_x] % 6
texture = theme * 3 + variant
```

If `RoomTextures` is omitted or `0`, no `texmap` is allocated and walls use the global
theme (`engine->theme`).

`F1`–`F6` always change the global theme, which also affects floors, ceilings, tinting
and the ambient light. With per-room textures enabled, room walls keep their assigned
themes; only walls outside room boxes and the floor/ceiling change globally. Press `G`
to force the global theme on every wall, or to return to the per-room themes.

Global themes are `BACKROOMS`, `OFFICE`, `POOL`, `GARAGE`, `MALL` and `INDUSTRIAL`.
Each one provides three wall variants, one floor and one ceiling texture.

### 4.6 Complete example

```txt
# Reproducible dungeon: the same seed and options always build the same map.
Width 49
Height 33
Seed 424242
Complexity 3
Rooms 18
RoomTextures 1
Hidden 3
```

Expected behaviour:

- fixed `49x33` grid (both odd, so no adjustment);
- 18 normal rooms plus 3 hidden rooms;
- wide main corridors (`Complexity 3 > 1`);
- per-room wall themes;
- extra loops only if `--imperfect` is also passed;
- identical layout on every run.

### 4.7 Validation

- `Width` or `Height` equal to `0` is rejected.
- Explicit `Width` or `Height` values below `9` are rejected.
- Even dimensions are made odd after validation.
- `argc > 3` is rejected.
- An unknown key aborts parsing and the program exits with status `1`.
- A malformed line with no value is ignored.
- `entry_*` and `exit_*` are range-checked, then overwritten by the generator.

---

## 5. Controls

| Action | Input |
| --- | --- |
| Move forward | `W` / `↑` |
| Move backward | `S` / `↓` |
| Strafe left | `A` |
| Strafe right | `D` |
| Rotate | `←` / `→` |
| Mouse look | Mouse motion; toggle with `Tab` |
| Run | `Left Shift` |
| Shoot | `Space` |
| Select pistol / shotgun / SMG | `1` / `2` / `3` |
| Restart | `R` |
| Minimap | `M` |
| Themes | `F1`–`F6` |
| Global / room walls | `G` |
| Pause menu | `Esc` |
| Quit | window close, or **Quit** in the menu |

### 5.1 Pause menu

`Esc` opens the pause menu. Player movement and sprite AI stop, but the frame keeps
rendering behind the panel.

| Action | Input |
| --- | --- |
| Move cursor | `↑` / `↓` or `W` / `S` |
| Change value | `←` / `→` or `A` / `D` |
| Activate | `Enter`, `KP Enter` or `Space` |
| Back / close | `Esc` or `Backspace` |

Pages:

| Page | Contents |
| --- | --- |
| **Resume** | Close the menu and return to play |
| **Map Select** | BACKROOMS, OFFICE, POOLROOMS, PARKING, MALL, INDUSTRIAL and RANDOM |
| **Configure** | Width, height, rooms, hidden rooms, complexity, theme, room walls and seed |
| **Weapons** | Active weapon plus its damage and pellet count |
| **Quit** | Exit the program |

Selecting a map preset overwrites the configure values with the preset and rebuilds the
dungeon immediately. `RANDOM` leaves size and room count automatic and draws a new seed
each time it is selected.

| Preset | Size | Rooms | Hidden | Complexity | Theme |
| --- | --- | --- | --- | --- | --- |
| BACKROOMS | 33 x 25 | 12 | 2 | 2 | BACKROOMS |
| OFFICE | 41 x 29 | 16 | 2 | 2 | OFFICE |
| POOLROOMS | 37 x 27 | 13 | 3 | 1 | POOL |
| PARKING | 49 x 31 | 18 | 2 | 2 | GARAGE |
| MALL | 45 x 31 | 20 | 3 | 2 | MALL |
| INDUSTRIAL | 51 x 33 | 18 | 3 | 3 | INDUSTRIAL |

---

## 6. Gameplay

### Goal

Find the green exit portal (`E`) and step on it. The HUD shows `YOU ESCAPED` when you
succeed.

### Health, armor, ammo and score

- Start: `100 HP`, `0 armor`, `60 ammo`, `0 score`.
- Enemies deal `6–18` damage depending on type. Armor absorbs half of the damage
  until it runs out.
- Medkits restore `25 HP` (capped at 100).
- Ammo boxes restore `16 ammo` (capped at 200).
- Armor pickups restore `25 armor` (capped at 100).
- Pickups give `+25 score`.
- Killing an enemy gives its score value: `+100` Lurker, `+160` Smiler, `+260` Brute.

### Weapons

| Weapon | Key | Damage | Pellets | Spread | Cooldown | Range |
| --- | --- | --- | --- | --- | --- | --- |
| PISTOL | `1` | 32 | 1 | 0.006 | 0.30 s | 14 |
| SHOTGUN | `2` | 16 | 6 | 0.110 | 0.85 s | 8 |
| SMG | `3` | 11 | 1 | 0.030 | 0.09 s | 11 |

Every shot costs 1 ammo and triggers a muzzle flash and screen shake. A pellet hits the
closest enemy inside its forward cone with a clear line of sight. The weapon can also be
changed from the **Weapons** menu page.

### Enemies

| Enemy | HP | Damage | Speed | Reach | Scale | Score |
| --- | --- | --- | --- | --- | --- | --- |
| LURKER | 55 | 6 | 1.35 | 1.10 | 1.00 | 100 |
| SMILER | 90 | 9 | 0.95 | 1.30 | 1.05 | 160 |
| BRUTE | 180 | 15 | 0.65 | 1.55 | 1.35 | 260 |

Enemies chase the player when they see them within 14 tiles. Each type has its own
speed, melee reach and attack cooldown, and an enemy hit flashes white for 0.16 seconds.

### Spawning

Sprites are placed randomly on walkable cells at startup:

- at least 2.5 tiles away from the player;
- no two sprites within 0.6 tiles of each other;
- enemies capped at 20, weighted roughly 55% Lurker, 30% Smiler and 15% Brute;
- barrels, lamps, health, ammo and armor share the remaining rolls;
- the exit portal is spawned separately on the `E` cell.

On restart (`R`), stats and sprites are reset, but the map layout is kept.

---

## 7. HUD and minimap

The HUD shows:

- `HP`, `ARMOR`, `AMMO`, `SCORE`;
- colored bars for health, armor and ammo;
- the active global theme and current weapon names;
- a centre crosshair;
- temporary messages (`MEDKIT +25 HP`, `THEME BACKROOMS`, `WEAPON SHOTGUN`,
  `SMILER DOWN +160`, ...).

The minimap is drawn at the top-right (or clamped to the left edge on very wide maps):

- grey walls;
- green exit;
- orange player marker;
- `M` toggles it.

---

## 8. Testing headlessly

SDL2 can run without a display:

```bash
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software timeout 2 ./raycaster
```

Exit code `124` means `timeout` killed a still-running loop; this is the expected healthy
result. Any other code indicates a startup failure.

Test all example configs:

```bash
for cfg in "" "config.txt" "config_default.txt" "config_seed.txt"; do
    SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software \
        timeout 2 ./raycaster $cfg
    echo "$cfg -> $?"
done
```

### Reproducibility check

Run the same seeded config twice and compare the map. Because the game has no textual
output, the practical approach is a small test harness that calls the generator
directly, or a screenshot comparison:

```bash
./raycaster config_seed.txt
# take screenshot / observe layout
./raycaster config_seed.txt
# layout must be identical
```

Remove the `Seed` line and the layout must change between runs.

---

## 9. Troubleshooting

### `SDL2/SDL.h: No such file or directory`

Install the development package, not just the runtime:

```bash
sudo apt install libsdl2-dev
```

### Window opens but keyboard behaves strangely on Wayland

Some Wayland/compositor combinations need `sdl2-compat` or an X11 session. Try:

```bash
SDL_VIDEODRIVER=x11 ./raycaster
```

### `stone.bmp` is ignored

The six shipped themes do not use the legacy BMP loader. The asset lookup is relative
to the current directory, but it is no longer part of the default theme set.

### `./raycaster config.txt` exits immediately

Check that:

- the file exists and is readable;
- every key is spelled exactly as in the table above;
- values are separated from keys by spaces;
- `Width` and `Height` are not `0`;
- no more than two arguments were passed.

### The dungeon changes even with a seed

Make sure `Seed` is in the config that is actually being loaded, and that no other
option changes. The generator is deterministic only for a fixed seed **and** a fixed
set of options. Width/height auto-sizing also consumes random numbers, so leaving
`Width`/`Height` out changes the sequence.

### Performance is low

- Make sure the build is optimized (`-O2` is already in `CFLAGS`).
- Try `SDL_RENDER_DRIVER=software` only for testing; hardware acceleration is faster.
- Reduce `RENDER_WIDTH` / `RENDER_HEIGHT` in `raycaster.h` for weaker machines.

---

## 10. File overview

| File | Purpose |
| --- | --- |
| `config.txt` | Classic map geometry (50x50 requested, bumped to 51x51) |
| `config_default.txt` | Default-style dungeon, 14 rooms, per-room textures |
| `config_seed.txt` | Fixed seed, 18 rooms + 3 hidden, 49x33 |
| `src/engine/stone.bmp` | Legacy bitmap path for the old stone generator (unused by default) |
| `src/engine/theme_palette.c` | Theme tint, accent and ambient colours |
| `src/engine/enemy_stats.c` | LURKER / SMILER / BRUTE roster |
| `src/engine/weapon_stats.c` | PISTOL / SHOTGUN / SMG roster |
| `src/menu/` | Pause menu, map presets and configure page |
