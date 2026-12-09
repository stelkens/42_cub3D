*This project has been created as part of the 42 curriculum by ltoscani and tstelken.*

# cub3D

## Description:
cub3D is a simple 3D game, built using raycasting techniques. It renders a pseudo-3D environment from a 2D map, allowing the player to navigate though a maze-like world.

## Features:
- Raycasting-based 3D rendering
- First-person player movement
- Wall textures and colors
- Keyboard controls
- Map parsing from .cub files

## Instructions:

Copie the the minilibx Folder in to the /lib folder and compile it.

### Compile

```bash
make
```

### Run

```bash
./cub3D maps/file_of_map.cub
```

Example:

```bash
./philo maps/ok_1.cub
```

A valid map must have the .cub extension. It must include four texture paths, one for each direction, identified by NO, SO, WE, and EA (e.g., NO ./textures/north.xpm).

It must also define the ceiling color using C and the floor color using F (e.g., C 150,100,20).

Finally, the file must contain a map that is fully enclosed by walls, including a player start position. The player is represented by a letter (N, S, E, or W), which indicates the initial viewing direction.
e.g.

111111  
100001  
10N001  
100001  
111111


## Resources:
- Linux manual pages
- AI tools were used for debugging, mathematics and understanding key concepts. All implementation were made by the autors.