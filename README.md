* This project has been created as part of the 42 curriculum by srichard*

# so_long

## Description

**so_long** is a small 2D puzzle/arcade game developed in C using the MiniLibx graphic library.
The goal of the project is to create a complete game from a map file (`.ber`), enforcing strict map validation rules, memory management, and basic graphical rendering.

In this game, the players controls a cat in a retro 1-bit pixel art universe. The objective is to collect all the fishbones scattered across the map before reaching the exit door, all while using the fewest number of moves possible.

Key features of this implementation include:
* Strict map parsing and validation (rectangular shape, enclosed walls, valid characters).
* Pathfinding verification using a recursive **Flood Fill** algorithm to ensure the game is beatable.
* Robust memory management.
* Custom 1-bit retro pixel art textures handling.

## Instructions

### Compilation
Clone the repository and compile the project using the provided Makefile:
```bash
make
```
This will compile the `libft` and the `so_long` executable.

### Execution
Run the game by passing a valid `.ber` map file as an argument:
```bash
./so_long maps/map.ber
```

### Controls
* **W/A/S/D**: Move the character Up, Left, Down and Right.
* **ESC** or **Window Close Button(X)**: Quit the game cleanly.

## Resources

* **MiniLibx Documentation**: graphic library documentation.
* **X11 Events**: Documentation on X Window System events for handling keyboard inputs and window management.
* **Flood Fill Algorithm**: Standard algorithmic logic used for verifying the map's path validity.

### Use of AI in this project
Artificial Intelligence (Google Gemini) was used as a learning assistant during the development of this project for the following tasks:
* **Debugging & Memory Management**: Assitance in interpreting `Valgrind` and `funcheck` reports to indentify and patch memomy leaks and segmentation faults.
* **Algorithmic Explanations**: Breaking down on the logic of the recursive Flood Fill algorithm for path validation.

