# Development Planning

This document describes how the project was planned, what was delivered, how it was
tested and what could come next.

---

## 1. Goals

### Functional

- Render a pseudo-3D world from a 2D grid using raycasting.
- Support smooth movement, collision sliding and mouse look.
- Add textured walls, floors and ceilings.
- Add billboard sprites with depth testing.
- Add three enemy types, three weapons, pickups and a win condition.
- Generate a dungeon with rooms, corridors, hidden rooms and a reproducible seed.
- Support six real-world themes, global colour tinting and per-room wall themes.
- Provide an in-game pause menu for maps, generation options and weapon choice.
- Provide a default configuration and example config files.

### Non-functional

- Pure C + SDL2, no external assets required.
- Compile cleanly with `-Wall -Wextra -Werror -O2`.
- Pass Norminette across the whole tree.
- Keep functions short and modules small.
- Run at a stable frame rate on a normal laptop.
- Be understandable: documentation for theory, usage and architecture.

### Non-goals

- Photorealistic graphics.
- GPU rendering.
- Networking or multiplayer.
- Save/load games.
- Full pathfinding for enemies.
- A level editor.

---

## 2. Phases

### Phase 0 — Bootstrap

- Repository layout, Makefile, libft.
- SDL2 window, renderer and streaming texture.
- Main loop with delta time and event polling.
- Clear screen and present a test buffer.

**Exit criteria:** window opens, closes cleanly, no leaks.

### Phase 1 — Raycasting core

- Player struct, direction and camera plane.
- `ft_init_ray`, DDA, perpendicular distance.
- Flat-colored wall strips.
- Movement and collision.

**Exit criteria:** walk around a test map and see walls at the correct distance.

### Phase 2 — Textures

- 64x64 texture abstraction.
- Procedural stone, brick, tech, wood, marble and hell themes.
- Wall texture coordinates and mirroring.
- Floor and ceiling casting.
- Distance and side shading.

**Exit criteria:** no obvious stretching, no fisheye, floor/ceiling follow the camera.

### Phase 3 — Sprites and gameplay

- Sprite list, sorting and projection.
- Wall z-buffer and sprite clipping.
- Barrels, lamps, pickups, enemies and exit portal.
- Hitscan shooting, enemy chase and melee damage.
- HUD, minimap, win/death overlays.

**Exit criteria:** sprites hide correctly behind walls, combat works, `R` restarts.

### Phase 4 — Dungeon generator

- Replace the recursive-backtracker map with rooms and corridors.
- Room shapes: rectangle, ellipse, cross.
- L-corridors, hidden rooms, wide corridors.
- Entry at room 0, exit at the farthest room.
- Per-room `texmap` and theme painting.
- Seeded RNG and default configuration.

**Exit criteria:** repeated runs with the same seed produce the same layout; different
seeds produce different layouts; hidden rooms are reachable.

### Phase 5 — Configuration and polish

- Parser for `Width`, `Height`, `Seed`, `Rooms`, `Hidden`, `Complexity`,
  `RoomTextures`, `entry_*`, `exit_*`.
- Default config and example configs.
- Optional `stone.bmp` loader.
- Head bob, screen shake, muzzle flash, messages.
- F1–F6 themes, minimap toggle, reset.

**Exit criteria:** all example configs start and run; invalid configs fail cleanly.

### Phase 6 — Hardening

- Fix segfault in floor/ceiling paint when the horizon was at the screen edge.
- Initialize the grid before generation.
- Free `texmap` on cleanup.
- Verify `make re` and Norminette.
- Headless smoke tests with SDL dummy driver.

**Exit criteria:** no crashes, no leaks, clean build, clean norm.

### Phase 7 — Documentation

- README with features, controls, config and theory.
- `docs/tutorial.md` (lodev-style).
- `docs/usage.md`.
- `docs/technologies.md`.
- `docs/planning.md`.
- `docs/architecture.md`.

**Exit criteria:** a new contributor can build, run and understand the engine from the
README and docs alone.

---

## 3. Milestones

| Milestone | Deliverable | Status |
| --- | --- | --- |
| M1 | Window + framebuffer | done |
| M2 | Raycast walls + collision | done |
| M3 | Textured walls + floor/ceiling | done |
| M4 | Sprites + z-buffer | done |
| M5 | Combat, pickups, HUD, minimap | done |
| M6 | Dungeon generator + seed | done |
| M7 | Config parser + examples | done |
| M8 | Norminette 100% + docs | done |

---

## 4. Test strategy

### 4.1 Build tests

```bash
make re
```

Must succeed with no warnings. `-Werror` turns any warning into a failure.

### 4.2 Style tests

```bash
norminette .
```

Every `.c` and `.h` file must be `OK!`.

### 4.3 Startup tests

```bash
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software timeout 2 ./raycaster
```

Run for:

- no arguments;
- `config.txt`;
- `config_default.txt`;
- `config_seed.txt`;
- `config_seed.txt --imperfect`.

Expected exit code: `124` (still running when killed).

### 4.4 Reproducibility tests

For a fixed seed and fixed options:

1. generate the map twice;
2. compare dimensions, entry/exit and a hash of the grid (or a screenshot);
3. the results must match exactly.

For different seeds:

1. generate twice with different seeds;
2. the results must differ.

### 4.5 Visual tests

- Walk into every wall orientation; textures must not stretch or flip incorrectly.
- Look up/down; floor and ceiling must stay textured.
- Stand behind a wall and confirm sprites are hidden.
- Verify the minimap marker matches the player position.
- Verify the exit portal is at the farthest room and is reachable.
- Verify hidden rooms are connected to room 0.

### 4.6 Gameplay tests

- Enemy sees the player, chases, attacks and can be killed.
- Armor absorbs half damage.
- Pickups cap at 100 HP / 100 armor / 200 ammo.
- Ammo cannot go below zero.
- Player dies at 0 HP; `R` restarts.
- Touching `E` sets the win state; `R` restarts.

### 4.7 Memory tests

```bash
valgrind --leak-check=full ./raycaster config_default.txt
```

The engine must free textures, the grid and the `texmap` on exit.

---

## 5. Risks and mitigations

| Risk | Impact | Mitigation |
| --- | --- | --- |
| Norminette limits split logic too aggressively | hard-to-follow code | context structs and clear module boundaries |
| 25-line limit vs. render loops | forced helper extraction | small `static` helpers per phase |
| Floor casting off-by-one at the horizon | segfault / artifacts | start at `horizon ± 1`, end at `-1` or `RENDER_HEIGHT` |
| Uninitialized grid | garbage map / crash | call `init_grid()` before generation |
| Even map dimensions | broken border | force odd width/height |
| Room placement crowded | fewer rooms than requested | rejection sampling with bounded attempts |
| Hidden rooms unreachable | soft lock | always connect hidden rooms to room 0 |
| Exit inside a wall | impossible win | validate and fall back to a random floor cell |
| `texmap` leak | memory leak | `free_texmap()` in cleanup |
| RNG shared with auto-size | seed layout changes when size changes | documented; fix size in reproducible tests |
| `--imperfect` ignored | misleading flag | extra loops only when the flag is set |

---

## 6. What was actually built

### Engine

- 640x360 internal framebuffer scaled to 1280x720.
- DDA raycasting with textured walls.
- Floor and ceiling casting.
- Distance and side shading.
- Billboarding sprites with z-buffer.
- Weapon, HUD, minimap and overlays.
- Procedural textures and optional BMP.

### Gameplay

- Player movement, run, mouse look, collision sliding.
- Health, armor, ammo, score.
- Hitscan shooting, enemy chase/melee, pickups.
- Win/death states and restart.

### Dungeon

- Room-and-corridor generator.
- Three room shapes.
- Variable room sizes.
- Hidden rooms connected to room 0.
- Entry/exit room selection.
- Per-room texture map.
- Seed reproducibility.
- Config parser and defaults.

### Quality

- `make re` clean with `-Wall -Wextra -Werror -O2`.
- Norminette 100% across the tree.
- Headless smoke tests.
- Seed hash verification.
- Documentation set in `docs/`.

### Deliberately left as legacy

The repository still contains the original recursive-backtracker helpers
(`generator.c`, `imperfect.c`, `maze_core.c`, `display.c`, `ft_42.c`). They are
compiled but the dungeon generator is now the active path. They are useful as a
reference and can be removed in a future cleanup.

---

## 7. Future work

### Short term

1. Remove or archive the legacy maze files and update the Makefile.
2. Add a `--seed n` command-line override (without editing a config file).
3. Add a `--dump` mode that prints the generated grid for testing.
4. Add a screenshot key.
5. Add a `--no-minimap` or `--theme n` flag.

### Medium term

1. Doors with opening animation.
2. Keys and locked doors.
3. Multiple weapons with different fire rates.
4. Enemy pathfinding around corners (A* on the grid).
5. Particle effects for impacts and blood.
6. Sound effects and music with SDL_mixer.

### Long term

1. Vertical look with a proper floor projection.
2. Dynamic lights and shadow casting.
3. Multi-level dungeons with stairs.
4. Save/load of seed + player state.
5. Map editor or external map format.
6. Optional OpenGL renderer for comparison.

---

## 8. Definition of done

The project is considered complete when:

- `make re` succeeds with no warnings;
- `norminette .` reports no errors;
- every example config starts and runs;
- the same seed produces the same dungeon;
- different seeds produce different dungeons;
- hidden rooms are reachable;
- the exit is reachable and triggers the win state;
- the player can die and restart;
- no crashes or leaks are found in manual testing;
- README and `docs/` explain how to build, run, configure and understand the code.
