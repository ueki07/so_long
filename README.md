# so_long

Minimal 2D maze game using MiniLibX. Move the player, collect all collectibles and reach the exit.

## Features
- Read maps from `.ber` files using [`get_next_line`](sources/get_next_line.c).
- Validate maps with [`check_map`](sources/checking.c) and path checks via [`find_p`](sources/check_path.c).
- Render map and handle controls with [`mlx_start`](sources/handle_mlx.c).

## Requirements
- Linux with X11
- C compiler (cc)
- Git
- The project uses MiniLibX (the Makefile clones and builds it automatically).

See build configuration in the [Makefile](Makefile).

## Build
From the project root:
```sh
make
```
This runs the rules in [Makefile](Makefile) and produces the `so_long` binary.

## Run
```sh
./so_long maps/map.ber
```
The binary expects a single `.ber` map file. Argument checking is implemented in [`main`](sources/main.c).

## Controls
- W / Up: move up (`move_top` in [sources/move.c](sources/move.c))
- A / Left: move left (`move_left` in [sources/move.c](sources/move.c))
- S / Down: move down (`move_bottom` in [sources/move.c](sources/move.c))
- D / Right: move right (`move_right` in [sources/move.c](sources/move.c))
- Esc: exit (handled in [sources/handle_mlx.c](sources/handle_mlx.c))

## Map format
- Extension: `.ber` (checked in [`main`](sources/main.c))
- Characters allowed: `1` wall, `0` floor, `P` player, `C` collectible, `E` exit (checked in [`checking.c`](sources/checking.c))
- Map must be rectangular, surrounded by walls, contain exactly one `P`, at least one `C`, and exactly one `E`.
- Example maps in the `maps/` folder:
  - [maps/map.ber](maps/map.ber)
  - [maps/map2.ber](maps/map2.ber)
  - [maps/a.ber](maps/a.ber)
  - [maps/test.ber](maps/test.ber)

Map reading and allocation are performed by [`read_map`](sources/handle_map.c) and helpers in [sources/utils2.c](sources/utils2.c).

## Project structure
- Source code: [sources/](sources/)
  - [`main`](sources/main.c) — program entry
  - [`handle_map`](sources/handle_map.c) — map reading/allocation
  - [`get_next_line`](sources/get_next_line.c) — file line reader
  - [`checking.c`](sources/checking.c) and [`checking2.c`](sources/checking2.c) — validation
  - [`check_path.c`](sources/check_path.c) — path reachability (`find_p`)
  - [`handle_mlx.c`](sources/handle_mlx.c) — MLX init and rendering (`mlx_start`)
  - [`move.c`](sources/move.c) — player movement handlers
  - [`utils.c`, `utils2.c`, `utils3.c`] — helpers
- Headers: [includes/so_long.h](includes/so_long.h)
- Maps: [maps/](maps/)
- Textures: [textures/](textures/) (place XPM files used by the program)

## Notes
- Textures must be XPM files named as used in [`set_img`](sources/main.c) (e.g. `textures/player.xpm`, `textures/none.xpm`, `textures/wall.xpm`, `textures/collec.xpm`, `textures/exit.xpm`).
- Path and collectible checks rely on [`fill_around`](sources/check_path.c).