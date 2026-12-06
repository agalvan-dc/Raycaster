# Technologies & Design Decisions

This document explains the stack, the rendering approach and the constraints that
shaped the implementation.

---

## 1. Stack at a glance

| Layer | Technology |
| --- | --- |
| Language | C (C99-style, no external runtime beyond libc) |
| Windowing / input | SDL2 (`SDL_Init`, `SDL_CreateWindow`, events) |
| Presentation | `SDL_Texture` streaming + `SDL_RenderCopy` |
| Math | `math.h` (`sqrt`, `sin`, `cos`, `fabs`, `floor`) |
| Local library | `libft` (strings, split, printf, get_next_line, atof, ...) |
| Textures | Procedural generation + optional BMP loader |
| Font | 5x5 bitmap font packed in `uint32_t` values |
| Dungeon | Custom room-and-corridor generator with seeded RNG |
| Build | GNU Make, `cc`, `-Wall -Wextra -Werror -O2` |
| Style | 42 Norminette (5 functions/file, 25 lines/function, 4 params, 5 locals) |
| Debugging | `gdb`, `valgrind`, SDL dummy driver |

---

## 2. Why SDL2?

SDL2 was chosen because it provides exactly the pieces a CPU raycaster needs without
imposing a scene graph, shaders or a 3D API:

- cross-platform window creation;
- an accelerated renderer;
- streaming textures (upload a CPU buffer every frame);
- keyboard and mouse events;
- relative mouse mode for FPS-style look.

The renderer is created with:

```c
SDL_CreateRenderer(window, -1,
    SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
```

and the internal framebuffer is a streaming texture:

```c
SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
    SDL_TEXTUREACCESS_STREAMING, 640, 360);
```

Each frame:

```c
SDL_LockTexture(screen, NULL, &raw, &pitch);
/* write RGBA pixels */
SDL_UnlockTexture(screen);
SDL_RenderClear(renderer);
SDL_RenderCopy(renderer, screen, NULL, NULL);
SDL_RenderPresent(renderer);
```

SDL handles scaling from `640x360` to `1280x720` and VSync pacing.

---

## 3. Why CPU rendering?

A raycaster is a perfect fit for CPU rendering:

- no mesh or geometry pipeline;
- one ray per column, one texel per pixel;
- deterministic memory access;
- no shader compilation or GPU-specific code;
- easy to debug with a framebuffer dump;
- portable to machines without a modern GPU (software renderer).

The engine keeps a single RGBA buffer and writes directly into it. This also makes
post-effects (shading, overlays, HUD) trivial.

### Resolution choice

```text
internal: 640 x 360  = 230,400 pixels
window:  1280 x 720  = 921,600 pixels
```

The internal resolution is one quarter of the window area, so the CPU works four times
less while the final image still looks crisp after scaling. It also keeps the DDA
cost at 640 rays per frame.

---

## 4. Procedural textures

No external texture pack is required. At startup the engine generates:

| Asset | Count | Source |
| --- | --- | --- |
| Wall themes | 6 | `wall_stone.c`, `wall_tech.c`, `wall_other.c` |
| Wall variants | 3 per theme = 18 | deterministic variants of each theme |
| Floors | 6 | `floor_pixels.c` + `floor_pixels2.c` |
| Ceilings | 6 | same pixel functions with different seeds |
| Sprites | 9 | items, three enemy types, barrel and exit |
| Weapon frames | 6 | 3 weapons x idle/firing in `sprite_weapon.c` |
| Font | 50 glyphs | packed 5x5 rows in `font.c` |

Themes:

```text
F1 BACKROOMS   F2 OFFICE   F3 POOL
F4 GARAGE      F5 MALL     F6 INDUSTRIAL
```

### Noise function

Textures use a small integer hash instead of a full Perlin implementation:

```c
int ft_noise2(int x, int y, int seed)
{
    uint32_t h = (uint32_t)(x * 374761393 + y * 668265263);
    h += (uint32_t)seed * 1442695041u;
    h ^= h >> 13;
    h *= 1274126177u;
    h ^= h >> 16;
    return ((int)(h & 255u));
}
```

It is fast, deterministic and good enough for stone, brick, wood, metal and lava.

### Optional BMP

`ft_load_bmp()` supports uncompressed 24/32-bit BMP files and the legacy
`ft_gen_stone()` path can still load `src/engine/stone.bmp`. The six real-world themes
shipped by the engine are fully procedural, so no external asset is required.

`ft_load_stone()` reads `src/engine/stone.bmp`. If the file is missing or invalid, the
procedural stone texture is generated instead. The BMP is scaled to `64x64` on load.

This gives artists a way to inject a hand-made texture without changing the code.

---

## 5. Bitmap font

The HUD uses a 5x5 font. Each glyph is stored as five rows of five bits:

```c
static uint32_t data[50] = {
    0x00E8C62E, /* '0' */
    ...
};
```

`ft_glyph_row(c, row)` extracts one row:

```c
(data[idx] >> (row * 5)) & 31
```

The renderer draws each set bit as a `scale x scale` rectangle. This avoids any font
library, keeps the binary small and works at any integer scale.

---

## 6. Math used by the engine

| Operation | Used for |
| --- | --- |
| `sqrt` | enemy distance, sprite distance, aim checks |
| `sin` / `cos` | player rotation, bob, shake, weapon sway |
| `fabs` | DDA delta distances, line-of-sight sampling |
| `floor` | wall texture coordinate fractional part |
| integer abs | wall variant selection, room cross shape |
| dot product | enemy/aim cone checks |
| inverse determinant | sprite camera transform |
| Euclidean distance | room exit selection, pickup radius |

The camera rotation uses a 2D rotation matrix:

```text
new_dir_x = dir_x * cos(a) - dir_y * sin(a)
new_dir_y = old_dir_x * sin(a) + dir_y * cos(a)
```

The same rotation is applied to the camera plane so the FOV stays aligned.

---

## 7. Dungeon generation technology

The generator is intentionally simple and deterministic:

- `rand()` / `srand()` from libc;
- rejection sampling for room placement;
- L-shaped corridors;
- per-room theme assignment;
- optional extra loops.

It is not a BSP tree, a cellular automaton or a Wave Function Collapse solver. The
room-and-corridor model was chosen because it produces readable spaces, supports
per-room themes naturally and fits the Norminette's function-size limits.

### Determinism

`rand()` is seeded once in `ft_load_map()`:

```c
if (map->has_seed)
    srand(map->seed);
else
    srand(time(NULL) ^ getpid());
```

Every random decision after that consumes the same sequence for the same seed and the
same options. This makes bug reports reproducible.

One subtlety: leaving `Width`/`Height` on auto makes auto-sizing consume random numbers
before room placement. A fixed seed plus auto-size is still deterministic, but changing
`Width`/`Height` changes the entire layout.

---

## 8. Build system

The Makefile:

- compiles `libft` first;
- compiles every `.c` in `SRCS`;
- links with `-lSDL2 -lm`;
- supports `all`, `clean`, `fclean`, `re`, `install`;
- uses `-Wall -Wextra -Werror -O2`;
- includes `-I. -I./src/libft -I./src/maze`.

Incremental builds work through the standard `%.o: %.c` rule.

---

## 9. Norminette constraints

The 42 Norminette imposes hard limits that directly influenced the architecture:

| Constraint | Consequence |
| --- | --- |
| 5 functions per file | rendering, sprites, textures and dungeon code split into many small files |
| 25 lines per function | long loops extracted into helpers |
| 4 parameters per function | context structs such as `t_floorctx`, `t_spriteview`, `t_wallcol` |
| 5 local variables | state moved into structs or split into phases |
| No `for`, `do`, `switch`, `goto` | all loops are `while`, all branches are `if`/`else if` |
| No ternary | explicit `if` blocks, even for simple clamps |
| Declarations first | variables declared at the top of each function |
| 80 columns | short names and wrapped conditions |
| Typedefs in headers | `raycaster.h` and `maze.h` hold all types |

The result is more verbose than typical C, but every function is small and easy to
test in isolation.

---

## 10. Testing tools

| Tool | Use |
| --- | --- |
| `make re` | catch warnings/errors with `-Werror` |
| `norminette .` | enforce the 42 style |
| `gdb` | catch segfaults with `-batch -ex run -ex bt` |
| `valgrind` | leaks and invalid reads/writes |
| `SDL_VIDEODRIVER=dummy` | run without a display |
| `SDL_RENDER_DRIVER=software` | avoid GPU/driver issues in CI |
| `timeout` | smoke-test the game loop |
| Small harnesses | hash the generated grid to verify seeds |

Example:

```bash
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software \
    timeout 2 ./raycaster config_seed.txt
```

A healthy run exits with code `124` (killed by `timeout`), not `1` (startup failure) or
`139` (segfault).

---

## 11. Performance budget

At `640x360`:

| Work | Rough cost |
| --- | --- |
| Floor + ceiling | ~230k texel reads + shading |
| Walls | 640 DDA traversals + ~230k texel reads |
| Sprites | a few thousand z-tested pixels |
| HUD / minimap | negligible |
| Texture upload | 640x360 RGBA = ~0.9 MB per frame |

At 60 FPS that is about 55 MB/s of texture upload, well within SDL's capabilities.

Techniques used:

- power-of-two texture size (`TEX_SIZE = 64`) and bitmask sampling;
- DDA instead of substeps;
- no allocation in the render loop;
- early exit when a sprite is behind the camera;
- column-level z-test for sprites;
- clamped frame delta;
- integer rectangle fills for HUD and minimap.

---

## 12. Limitations and trade-offs

- **No vertical look as real 3D**: pitch is simulated by shifting the horizon, so very
  large pitch angles would break the projection. The engine keeps the horizon within
  safe bounds.
- **No transparency sorting for walls**: only sprites are z-tested; there are no
  transparent walls.
- **No dynamic lights**: shading is distance-based.
- **No asset pipeline**: textures are procedural, with one optional BMP exception.
- **Grid-based collision**: the player is a square-ish radius test, not a full polygon.
- **Enemies use simple steering**: direct chase with axis-separated collision, no path
  finding around walls.
- **Single-threaded**: rendering and gameplay run on one thread.

These are deliberate choices to keep the code Norminette-compliant, portable and easy
to understand.

---

## 13. Why not OpenGL / Vulkan / a game engine?

Because the point of the project is the algorithm. A raycaster written with a GPU
pipeline would hide the DDA, the projection math and the z-buffer behind shaders and
matrices. Writing it on the CPU makes every step explicit and debuggable — and it is
fast enough at the chosen resolution.

The same reasoning applies to the dungeon: a library or a full graph algorithm would
work, but a small custom generator demonstrates the actual mechanics (placement,
rejection sampling, carving, connectivity, themes).
