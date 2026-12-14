*This project has been created as part of the 42 curriculum by jeonhan, sunhnoh.*

# cub3D

## Description

cub3D is a small first-person 3D maze renderer inspired by **Wolfenstein 3D** (id Software, 1992).
It uses the **ray-casting** technique to turn a 2D grid map into a 3D view in real time, using the
**MiniLibX** graphics library on Linux (X11).

The goal of the project is to practise:

- reading and checking a configuration file (`.cub`) safely,
- the math behind ray-casting (vectors, the DDA grid traversal, perspective projection),
- drawing pixels into an image buffer and mapping textures onto walls,
- handling window events (keyboard input, closing the window) with an event loop.

### Overview

The program runs in three stages:

1. **Argument check**: exactly one argument, and it must be a file ending in `.cub`.
2. **Parsing** (`srcs/parsing/`): the file is read line by line and checked.
   - Six elements: four wall textures (`NO`, `SO`, `WE`, `EA`), the floor colour (`F`)
     and the ceiling colour (`C`).
   - The map comes last. It is padded with spaces into a rectangle and checked so that
     it is fully closed by walls.
   - The player's start position and view direction are taken from the map.
3. **Rendering** (`srcs/render/`): for each screen column, one ray is cast from the player.
   - The DDA algorithm finds the first wall the ray hits.
   - The matching texture column is drawn, scaled by the distance to the wall.
   - The floor and ceiling are filled with their colours.

The window is redrawn whenever the player moves or turns.

## Instructions

### Requirements

- Linux with X11 (`libx11-dev`, `libxext-dev`), `zlib`
- `cc`, `make`
- `libft` is included in `lib/` and is built by the Makefile.
- `minilibx-linux` is **not** included in this repository. Before building, place the MiniLibX directory into `lib/minilibx-linux/`

### Build

```sh
make        # builds ./cub3D
make clean  # removes object files
make fclean # removes object files and the binary
make re     # rebuilds everything
```

The project is compiled with `-Wall -Wextra -Werror`.

### Run

```sh
./cub3D path/to/map.cub
```

### Controls

| Key | Action |
|---|---|
| `W` / `S` | Move forward / backward |
| `A` / `D` | Move left / right (strafe) |
| `←` / `→` | Turn the camera left / right |
| `ESC` or the window's close button | Quit the program cleanly |

### Map file format (`.cub`)

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

        1111111111111111111111111
        1000000000110000000000001
        1011000001110000000000001
        1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

**Elements**

- The six elements may appear in any order, before the map. Empty lines between them are allowed.
- The identifier and its value are separated by one or more spaces. Spaces before the identifier
  and after the value are allowed. Tabs are not allowed.
- `NO`, `SO`, `WE`, `EA`: the path to an `.xpm` texture. If the file cannot be loaded, the program
  stops with an error when the textures are loaded.
- `F`, `C`: an RGB colour written as `R,G,B`, where each value is an integer from 0 to 255.
  No spaces are allowed inside the colour value.
- An identifier that is missing, unknown, or given more than once is an error.

**Map**

- The map is always the last thing in the file.
- Allowed characters: `0` (empty floor), `1` (wall), ` ` (space, i.e. void), and exactly one of
  `N`, `S`, `E`, `W` (the player's start position and the direction they face).
- The map must be closed by walls. Every floor cell and the player cell must be fully surrounded
  by walls, so that no `0` touches a space or the edge of the map.
- Rows may have different lengths. Shorter rows are padded with spaces internally.
- An empty line inside the map is an error. Empty lines after the map are allowed.

If the file is not valid, the program prints `Error` followed by a short message explaining the
problem, and exits with a non-zero status.

## Resources

### References

- Lode Vandevenne, *Raycasting* tutorial: https://lodev.org/cgtutor/raycasting.html
  (camera plane, DDA, texture mapping)
- MiniLibX documentation (42 Docs): https://harm-smits.github.io/42docs/libs/minilibx
- `man` pages bundled in `lib/minilibx-linux/man/`
- Namu Wiki (Korean), *Ray casting*: https://namu.wiki/w/%EB%A0%88%EC%9D%B4%EC%BA%90%EC%8A%A4%ED%8C%85

### Use of AI

AI tools (Anthropic Claude, Google Gemini, etc.) were used as a **study and review assistant**.
All design decisions were made by the team, and the code was written and reviewed by us.

**Parsing (sunhnoh)**

- **Understanding the subject**: translating and summarising the subject, and discussing the
  unclear rules (leading spaces, tabs, spaces inside RGB values, map islands, empty lines
  after the map) before choosing our own rules.
- **Learning concepts**: explanations of C `union` and byte order (used to pack the RGB colour),
  compound literals, and how the rendering side uses the parsed data.
- **Algorithm design**: talking through how to check that the map is closed by walls (checking the
  outline, then checking the neighbours of every space cell), mostly as guiding questions.
- **Testing and review**: writing test `.cub` files (valid and invalid), running them under
  `valgrind` to find memory and file-descriptor leaks, and pointing out bugs such as operator
  precedence mistakes and double frees.
- **Git**: writing commit messages in the Conventional Commits style.

**Rendering (jeonhan)**

- **Learning concepts**: the math needed for ray-casting (radians, 2D unit direction vectors and
  the camera plane, 2D rotation matrices, vector normalization, the DDA algorithm, fisheye
  correction using the perpendicular distance, linear XPM texture mapping), and how MiniLibX
  image buffers and X11 event hooks work.
- **Code review**: after implementation, checking that the subject requirements are met, edge
  cases, compliance with the `Makefile` and `norminette` rules, and memory leaks and MLX resource
  release paths using `valgrind`.
- **Generating visualizations**: creating diagrams and visual aids for geometric ideas that are
  hard to grasp from formulas alone, such as ray casting, DDA grid traversal, fisheye distortion
  and perpendicular-distance correction, wall hit coordinates and texture mapping.
- **Edge case checks**: checking rendering and control boundary conditions, such as the view and
  left-right flipping of wall textures for all four spawn directions, normalizing diagonal
  movement speed, and per-axis wall collision with `MARGIN`.
