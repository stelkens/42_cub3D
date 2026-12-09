*This project was developed as part of the 42 curriculum by ltoscani and tstelken.*

# cub3D

## Description

cub3D is a 3D graphical project inspired by the classic game Wolfenstein 3D. Using raycasting techniques, it transforms a 2D map into a pseudo-3D environment, allowing the player to explore a maze from a first-person perspective.

The project focuses on fundamental concepts of computer graphics, raycasting, mathematical calculations, event handling, and file parsing.

## Features

Raycasting Engine: Real-time rendering of a 3D perspective from a 2D map.
Player Movement: First-person navigation through the environment.
Wall Textures: Different textures for each cardinal direction (North, South, East, West).
Custom Colors: Configurable floor and ceiling colors.
Map Parsing: Reads and validates custom .cub configuration files.
Keyboard Controls: Responsive player movement and camera rotation.
MiniLibX: Graphics rendering and window management.
Installation & Compilation

## Clone the repository:

``` bash
git clone <repository-url>
cd cub3D
```

## Compile the project using the provided Makefile:

```bash
make
```


The Makefile handles the compilation of the project, including the MiniLibX library (by 42School) and the Libft library (by @stelkens).

## Usage

Run the executable with a valid .cub map file:

```bash
./cub3D maps/example.cub
```

## Map Configuration

The game uses .cub files to define textures, colors, and the map layout.

A valid configuration file must contain the following elements:

### Textures

Four texture paths, one for each cardinal direction:

```text
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm
```


### Colors

RGB values defining the ceiling and floor colors:

```text
C 150,100,20
F 50,50,50
```

### Map

The map consists of the following characters:

| Character | Description |
|-----------|-------------|
| `1` | Wall |
| `0` | Empty space |
| `N` | Player facing North |
| `S` | Player facing South |
| `E` | Player facing East |
| `W` | Player facing West |

The map must be fully enclosed by walls and contain exactly one player starting position.

Example:

```text
111111
100001
10N001
100001
111111
```

## Controls

| Key | Action |
|-----|--------|
| `W` / `↑` | Move forward |
| `S` / `↓` | Move backward |
| `A` | Move left |
| `D` | Move right |
| `←` | Rotate camera left |
| `→` | Rotate camera right |
| `ESC` | Exit the game |



## Screenshots
Gameplay


![cub3D Gameplay](screenshots/cub3D_preview.png)

## Resources & Acknowledgements
Linux manual pages<br> 
MiniLibX documentation form the 42School<br> 
Mathematical concepts related to raycasting and 3D projection<br> 
AI tools were used for debugging, mathematical assistance, and understanding key concepts. All implementation and development work was carried out by the authors.

Developed with C as part of the 42 curriculum.
