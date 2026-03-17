# Maze Generation

A C-based maze generator using the **Recursive Division** algorithm. Generates randomized 2D mazes of custom dimensions via CLI arguments, places a random start position, and solves the maze using iterative DFS to find the exit at the bottom-right corner. Built with modular architecture and Valgrind-verified memory safety.

## How It Works

1. **Maze creation** — allocates a 2D grid of `Cell` structs, each tracking four walls (north, south, east, west).
2. **Wall generation** — the Recursive Division algorithm splits the grid with walls and carves a single random passage through each, ensuring every cell is reachable.
3. **Start position** — a random starting cell is chosen.
4. **Path solving** — an iterative DFS with a parent map reconstructs the full path from start to the exit (bottom-right corner).

## Project Structure

```
.
├── main.c                  # Entry point, CLI argument parsing
├── maze_generation.c/h     # Core data structures and wall generation
├── create_maze.c/h         # Maze memory allocation
├── destroy_maze.c/h        # Maze memory cleanup
├── start_position_init.c/h # Random start cell selection
├── search_exit.c/h         # Iterative DFS solver
├── valid_neighbors.c/h     # Neighbor validation utilities
├── print_maze.c/h          # Maze rendering
└── makefile                # Build system
```

## Build & Run

**Requirements:** GCC, Make

```bash
# Build
make

# Run with custom dimensions (width x height)
./maze <width> <height>

# Examples
./maze 10 8
./maze 20 15
```

## Makefile Targets

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make clean` | Remove build artifacts |
| `make rebuild` | Clean and recompile |
| `make debug` | Build with debug symbols |
| `make release` | Build with `-O2` optimizations |
| `make test-sizes` | Run with 5x5, 10x8, and 15x12 mazes |
| `make valgrind` | Quick memory leak check |
| `make valgrind-full` | Full Valgrind report (saved to `valgrind-report.txt`) |
| `make count` | Show lines of code per file |

## Memory Safety

The project is tested with [Valgrind](https://valgrind.org/). Run `make valgrind-test` to check multiple maze sizes for leaks.

```bash
make valgrind-test
```

## Algorithm Details

### Recursive Division

The maze is initialized with all internal walls open. The algorithm then:
- Picks a random horizontal or vertical split line within the current region.
- Carves one random passage through the wall.
- Recurses on each sub-region until regions are too small to divide.

This guarantees a **perfect maze** — exactly one path exists between any two cells.

### Iterative DFS Solver

The solver uses an explicit stack (no recursion) and a flat `parent_map` array to track how each cell was reached. Once the exit is found, the path is reconstructed backwards into a linked list.
