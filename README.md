# Raycaster
A Raycast engine, written in C, with nothing but the SDL (Simple DirectMedia Layer) and HONOR  (by agalvan-)

# Raycaster Engine

> *A 3D graphical representation project inspired by the legendary Wolfenstein 3D, built from scratch in C.*

This project implements a pseudo-3D engine using the **Raycasting** algorithm. It transforms a 2D map matrix into a 3D perspective environment, allowing the player to navigate through a labyrinth, handle collisions, and find the exit point. Developed following strict C programming standards (Norminette) and utilizing the SDL2 library for window and event management.

---

## Features Included

* **Raycasting Rendering Engine:** Real-time 3D projection of a 2D grid.
* **Smooth Movement & Sliding Collisions:** The player can glide along walls without getting stuck, separating axis checks.
* **Advanced Camera Controls:** Look around smoothly using **Mouse Motion**, combined with Keyboard (WASD / Arrows) for strafing and movement.
* **Dynamic Minimap:** A real-time 2D top-down view showing the map, the player's position, the field of view (direction vector), and the exit.
* **Smart Exit Generation:** The exit (`E`) automatically falls back to a randomized safe floor tile if the map configuration attempts to spawn it inside a wall.
* **Flat Shading:** Different wall colors (dark grey / light grey) depending on whether the ray hits a North/South or East/West wall, enhancing depth perception.

---

## Theoretical Aspects: How it Works

The engine relies on mathematics and linear algebra to fake a 3D world. Instead of drawing 3D polygons, it casts rays for every vertical pixel column of the screen.

### 1. Vectors and Camera Plane

The player is represented by a position vector $\vec{P}$ and a direction vector $\vec{D}$. To create a Field of View (FOV), we use a camera plane vector $\vec{C}$ that is perpendicular to the direction vector.

For every x-coordinate on the screen (from $0$ to $Width$), we calculate the camera space (ranging from $-1$ to $1$) and the ray direction:


$$camera\_x = \frac{2x}{Width} - 1$$

$$ray\_dir\_x = dir\_x + plane\_x \cdot camera\_x$$

$$ray\_dir\_y = dir\_y + plane\_y \cdot camera\_x$$

### 2. DDA Algorithm (Digital Differential Analyzer)

To optimize rendering, we don't move the ray pixel by pixel. Instead, the DDA algorithm jumps directly from one grid line (X or Y) to the next.
We calculate the hypotenuse distance needed to travel from one X or Y grid line to the next:


$$delta\_dist\_x = \left\vert{} \frac{1}{ray\_dir\_x} \right\vert{}$$

$$delta\_dist\_y = \left\vert{} \frac{1}{ray\_dir\_y} \right\vert{}$$


The ray steps through the grid until it encounters a matrix cell equal to `WALL`.

### 3. Perpendicular Wall Distance

To avoid the "fisheye effect" (where walls look curved), we calculate the perpendicular distance to the camera plane rather than the Euclidean distance:


$$perp\_wall\_dist = \frac{map\_x - pos\_x + \frac{1 - step\_x}{2}}{ray\_dir\_x}$$


This distance dictates the height of the vertical line drawn on the screen.

### 4. Rotation Matrix

When the player moves the mouse or uses the rotation keys, the direction and camera plane vectors are rotated using a standard 2D rotation matrix by angle $\theta$:


$$\begin{pmatrix} x' \\ y' \end{pmatrix} = \begin{pmatrix} \cos(\theta) & -\sin(\theta) \\ \sin(\theta) & \cos(\theta) \end{pmatrix} \begin{pmatrix} x \\ y \end{pmatrix}$$

---

## Compilation and Dependencies

This project uses **SDL2**. Ensure you have the library installed on your system.
For Linux (Fedora/Ubuntu), especially under Wayland, the `sdl2-compat` package might be required for proper key scancode parsing.

To compile the project, run:

```bash
make

```

This will generate the executable. To clean object files or completely recompile:

```bash
make clean
make fclean
make re

```

---

## Usage

Run the program by passing a valid map configuration file as an argument:

```bash
./raycaster config.txt

```

### Controls

| Action | Key / Input |
| --- | --- |
| **Move Forward** | `W` or `Up Arrow` |
| **Move Backward** | `S` or `Down Arrow` |
| **Strafe Left** | `A` or `Left Arrow` |
| **Strafe Right** | `D` or `Right Arrow` |
| **Rotate Camera** | `Mouse Movement` |
| **Quit Game** | `ESC` or Window Close |

### Objective

Navigate the maze, check your minimap to orient yourself, and step on the **Green Square (Exit)** to achieve HONOR!
