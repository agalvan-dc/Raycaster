# Raycasting Tutorial

> A from-scratch explanation of the algorithm used by this engine, in the spirit of
> [Lode Vandevenne's raycasting tutorial](https://lodev.org/cgtutor/raycasting.html),
> but mapped to the actual files in this repository.

This document assumes you know basic C and 2D vectors. It does not assume any prior
graphics experience.

---

## 1. The big idea

A raycaster fakes a 3D world from a 2D grid. The grid is the dungeon:

```text
################
#..............#
#..####..####..#
#..#........#..#
#..#..####..#..#
#.....#..#.....#
#..####..####..#
#..............#
################
```

The player stands somewhere on the floor. For each vertical column of the screen, the
engine shoots a ray into the grid and asks:

> How far did this ray travel before it hit a wall?

If a wall is close, its projected strip is tall. If it is far away, the strip is short.
Drawing one strip per column creates the illusion of a 3D corridor.

The complete frame is built on the CPU into an RGBA buffer. SDL2 only uploads that
buffer to the window.

---

## 2. Coordinates

The map is a 2D array of `char`:

- `#` — wall
- `4` — the 42 block, treated as a wall
- `' '` — floor
- `E` — exit cell

Grid coordinates are integers. World coordinates are doubles measured in cells:

```text
world (3.5, 2.5)  ->  centre of grid cell (3, 2)
```

The conversion used by the generator is:

```c
grid_x = (int)world_x + width / 2;
grid_y = height / 2 - (int)world_y;
```

`t_maze` stores the grid, its dimensions, the entry/exit and the per-room texture map.

---

## 3. Player and camera

`t_player` stores:

```c
double pos_x, pos_y;      /* where the player is                    */
double dir_x, dir_y;      /* where the player looks (unit vector)   */
double x_plane, y_plane;  /* camera plane, perpendicular to dir     */
```

The direction vector points forward. The camera plane spans the horizontal field of
view. Its length controls the FOV:

```text
plane_length = tan(FOV / 2)
```

The engine uses `FOV_PLANE = 0.72`, so:

```text
FOV = 2 * atan(0.72) ~= 71.5 degrees
```

The initial camera points north (`dir = (0, -1)`) with a horizontal plane
(`plane = (0.72, 0)`).

---

## 4. Generating one ray per column

For screen column `x` in `[0, RENDER_WIDTH)`:

```c
cam_x = 2.0 * x / RENDER_WIDTH - 1.0;
ray_x = dir_x + x_plane * cam_x;
ray_y = dir_y + y_plane * cam_x;
```

- `cam_x = -1` is the left edge of the screen.
- `cam_x = 0` is the centre.
- `cam_x = +1` is the right edge.

This is exactly `ft_init_ray()` in `src/engine/ray_init.c`.

---

## 5. DDA grid traversal

Walking the ray in tiny increments is slow and imprecise. DDA (Digital Differential
Analyzer) jumps from one grid line to the next.

### 5.1 Delta distances

The distance the ray travels to cross one full cell in X or Y is:

```text
delta_x = |1 / ray_x|
delta_y = |1 / ray_y|
```

If a component is zero, the ray never crosses that axis; the engine uses `1e30` as a
safe infinity.

### 5.2 Initial side distances

Let `map_x = (int)pos_x`, `map_y = (int)pos_y`.

If `ray_x < 0`, the next vertical line is on the left:

```text
step_x      = -1
side_dist_x = (pos_x - map_x) * delta_x
```

Otherwise it is on the right:

```text
step_x      = +1
side_dist_x = (map_x + 1 - pos_x) * delta_x
```

The same logic applies to Y.

### 5.3 Stepping

At every iteration, advance the axis with the smaller side distance:

```text
if side_dist_x < side_dist_y:
    side_dist_x += delta_x
    map_x       += step_x
    side        = 0          // hit a vertical wall
else:
    side_dist_y += delta_y
    map_y       += step_y
    side        = 1          // hit a horizontal wall
```

Then test the new cell. Stop when it is a wall or when the coordinates leave the map.

This is `ft_perform_dda()` in `src/engine/ray_dda.c`.

### 5.4 Why not just step by 0.01?

Because DDA visits only the cells the ray actually crosses, not the empty space between
grid lines. It is both faster and exactly aligned with the grid.

---

## 6. Projecting the wall

### 6.1 Perpendicular distance

If you use the Euclidean distance to the hit point, walls at the edge of the screen
look farther than walls in the centre, producing a fisheye distortion.

The fix is to use the distance projected onto the camera direction. DDA already gives
it for free:

```text
if side == 0:  perp = side_dist_x - delta_x
else:          perp = side_dist_y - delta_y
```

### 6.2 Wall height

```text
line_height = RENDER_HEIGHT / perp
```

A wall at distance `1.0` fills the screen height. A wall at distance `2.0` fills half,
and so on.

The strip is centred on the horizon:

```text
draw_start = horizon - line_height / 2
draw_end   = horizon + line_height / 2
```

The horizon is normally `RENDER_HEIGHT / 2`, but the engine adds pitch, head bob and
screen shake to it. This is why looking up/down shifts the whole world without moving
the player.

### 6.3 Clipping

The strip can extend beyond the screen. Clamp:

```text
draw_start = max(draw_start, 0)
draw_end   = min(draw_end, RENDER_HEIGHT - 1)
```

The original unclipped start is still needed for texture mapping, which is why
`t_wallcol` keeps both `start` and the clamped `draw_start` from the ray.

This is `ft_calculate_line()` in `src/engine/ray_line.c`.

---

## 7. Texturing the wall

### 7.1 Horizontal coordinate

Where exactly did the ray hit the wall texture?

For a vertical wall (`side == 0`):

```text
wall_x = pos_y + perp * ray_y
```

For a horizontal wall (`side == 1`):

```text
wall_x = pos_x + perp * ray_x
```

Take the fractional part:

```text
wall_x -= floor(wall_x)
```

Multiply by texture width to get the column:

```text
tex_x = (int)(wall_x * tex_width)
```

Mirror the coordinate for some orientations so the texture is not flipped:

```c
if ((side == 0 && ray_x > 0) || (side == 1 && ray_y < 0))
    tex_x = tex_width - tex_x - 1;
```

### 7.2 Vertical coordinate

The texture must be sampled from top to bottom across the wall strip:

```text
step    = tex_height / line_height
tex_pos = (draw_start - strip_start) * step
```

At each pixel:

```text
tex_y = (int)tex_pos & (TEX_SIZE - 1)
tex_pos += step
```

The mask is valid because every procedural texture is `64x64` (`TEX_SIZE` is a power of
two). `ft_draw_wall()` in `src/engine/render_walls.c` does this in the inner loop.

---

## 8. Shading and fog

Two cheap effects add depth:

1. **Distance shading** — farther walls are darker:
   ```text
   shade = 256 - perp * 11
   ```
2. **Side shading** — horizontal walls are darker than vertical walls:
   ```text
   if side == 1: shade = shade * 3 / 4
   ```

Clamp the result to a minimum so distant walls do not become pure black.

`ft_shade()` multiplies each RGB channel by `factor / 256`.

---

## 9. Floor and ceiling casting

The floor cannot be drawn as a flat colour if the camera can look up and down. Instead,
the engine casts the floor per row.

For row `y` below the horizon, let `p = y - horizon`. The distance to the floor at that
row is:

```text
row_distance = (0.5 * RENDER_HEIGHT) / p
```

The leftmost world point of the row is:

```text
floor_x = pos_x + row_distance * ray_dir_left_x
floor_y = pos_y + row_distance * ray_dir_left_y
```

where:

```text
ray_dir_left_x = dir_x - plane_x
ray_dir_left_y = dir_y - plane_y
```

The step between adjacent screen pixels is:

```text
step_x = row_distance * (ray_dir_right_x - ray_dir_left_x) / RENDER_WIDTH
step_y = row_distance * (ray_dir_right_y - ray_dir_left_y) / RENDER_WIDTH
```

Then the engine simply walks the row:

```text
for x in 0..WIDTH:
    sample floor texture at (floor_x, floor_y)
    floor_x += step_x
    floor_y += step_y
```

For the ceiling, use the rows above the horizon and the same formula with the mirrored
distance. The implementation uses two calls to `ft_paint_half()` with `step = 1` for the
floor and `step = -1` for the ceiling.

See `src/engine/render_floor.c`.

---

## 10. Sprites and the z-buffer

Sprites are flat textures that always face the camera (billboards). They are not part
of the grid, so they need a different transformation.

### 10.1 Camera-space transform

Let `(sx, sy)` be the sprite position. Relative to the player:

```text
rx = sx - pos_x
ry = sy - pos_y
```

The inverse camera matrix gives camera-space coordinates:

```text
inv_det = 1 / (plane_x * dir_y - dir_x * plane_y)

tx = inv_det * ( dir_y * rx - dir_x * ry)
ty = inv_det * (-plane_y * rx + plane_x * ry)
```

`ty` is the depth in front of the camera. If `ty <= 0`, the sprite is behind the player
and is skipped.

### 10.2 Screen projection

```text
screen_x = (WIDTH / 2) * (1 + tx / ty)
sprite_h = (HEIGHT / ty) * scale
sprite_w = sprite_h
```

Each sprite type has a different scale: pickups are small, the exit portal is tall.

### 10.3 Depth test

Walls are drawn first and store their perpendicular distance in `z_buffer[x]`. When
drawing a sprite column:

```c
if (sprite_depth < z_buffer[x])
    draw_column();
```

This hides sprites behind walls without any 3D geometry or sorting against walls.
Sprites are sorted back-to-front only among themselves, so transparent pixels blend in
the right order.

See `src/engine/sprite_project.c`, `sprite_sort.c` and `sprite_render.c`.

---

## 11. Putting the frame together

The actual order in `ft_render_frame()` is:

```text
1. lock the streaming texture
2. compute horizon from pitch + bob + shake
3. paint floor and ceiling
4. cast walls (fills z_buffer)
5. sort and draw sprites
6. draw weapon
7. draw HUD / minimap / overlays
8. unlock, copy to renderer, present
```

Walls must come before sprites because sprites rely on `z_buffer`. Floor/ceiling can
come first because walls overwrite them where needed.

---

## 12. Performance notes

The internal resolution is `640x360`:

```text
640 * 360 = 230,400 pixels per frame
```

For each frame the engine does:

- `640` DDA traversals;
- `230,400` wall/floor/ceiling pixel writes (approximately);
- `S` sprite projections and z-tested columns;
- `230,400` texture upload to SDL.

At 60 FPS this is about 13.8 million pixels per second, which is very manageable on a
CPU. Scaling to `1280x720` is done by SDL on the GPU (or by the software renderer if no
GPU is available).

Other optimizations:

- textures are `64x64` and sampled with a bitmask instead of modulo;
- DDA visits only grid cells, not arbitrary substeps;
- the frame delta is capped so physics does not explode after a long pause;
- sprite sorting is insertion sort over active sprites only (usually a few dozen);
- no per-pixel allocation: all buffers are allocated once at startup.

---

## 13. Where to read the code

| Concept | File |
| --- | --- |
| Camera plane and ray setup | `src/engine/ray_init.c` |
| DDA | `src/engine/ray_dda.c` |
| Distance and line height | `src/engine/ray_line.c` |
| Wall texture selection | `src/engine/render_walls.c` |
| Floor/ceiling casting | `src/engine/render_floor.c` |
| Sprite projection | `src/engine/sprite_project.c` |
| Sprite depth test | `src/engine/sprite_render.c` |
| Frame orchestration | `src/engine/render_frame.c` |
| Map generation | `src/maze/dungeon*.c` |

---

## 14. Exercises

If you want to extend the engine:

1. Add doors: treat a door cell as a wall with a different texture and animate its
   opening by shifting the texture offset.
2. Add vertical camera movement (real pitch) by changing the floor-casting projection.
3. Add transparent walls (glass) by continuing the DDA past the first hit and blending
   the results.
4. Add sprite shadows by darkening floor pixels under each sprite.
5. Replace the procedural textures with a tiny PNG/BMP asset pipeline.
6. Add a second weapon with a different fire rate and damage cone.

Each of these fits the current module boundaries without rewriting the renderer.
