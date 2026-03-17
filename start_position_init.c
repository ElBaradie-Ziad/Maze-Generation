#include "start_position_init.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

/*
 * Auxiliary function to check if a cell is accessible
 * A cell is accessible if it's not completely surrounded by walls
 */
static bool is_cell_accessible(Cell* cell) {
    if (cell == NULL) {
        return false;
    }

    // A cell is accessible if at least one direction is not a wall (0)
    // Borders (-1) are accepted as they represent maze boundaries
    return (cell->north != 0 || cell->south != 0 || cell->west != 0 || cell->east != 0);
}

/*
 * Auxiliary function to validate preconditions
 */
static bool validate_preconditions(Maze* maze) {
    if (maze == NULL) {
        fprintf(stderr, "Error: maze is NULL\n");
        return false;
    }

    if (maze->matrix == NULL) {
        fprintf(stderr, "Error: maze->matrix is NULL\n");
        return false;
    }

    if (maze->height <= 0 || maze->width <= 0) {
        fprintf(stderr, "Error: invalid maze dimensions (height=%d, width=%d)\n", 
                maze->height, maze->width);
        return false;
    }

    return true;
}

Cell* start_position_init(Maze* maze) {
    // Precondition validation
    if (!validate_preconditions(maze)) {
        return NULL;
    }

    // Initialize random number generator
    static bool srand_initialized = false;
    if (!srand_initialized) {
        srand((unsigned int)time(NULL));
        srand_initialized = true;
    }

    // Array to store accessible cells
    Cell** accessible_cells = malloc(maze->height * maze->width * sizeof(Cell*));
    if (accessible_cells == NULL) {
        fprintf(stderr, "Error: memory allocation failed\n");
        return NULL;
    }

    int accessible_count = 0;

    // Traverse all cells to find accessible ones
    for (int i = 0; i < maze->height; i++) {
        for (int j = 0; j < maze->width; j++) {
            Cell* current_cell = &(maze->matrix[i][j]);

            // Verify that coordinates are consistent
            assert(current_cell->coord.row == (unsigned int)i);
            assert(current_cell->coord.column == (unsigned int)j);

            if (is_cell_accessible(current_cell)) {
                accessible_cells[accessible_count] = current_cell;
                accessible_count++;
            }
        }
    }

    Cell* selected_cell = NULL;

    if (accessible_count > 0) {
        // Randomly select an accessible cell
        int random_index = rand() % accessible_count;
        selected_cell = accessible_cells[random_index];

        // Update the maze's current position
        maze->current_Pos = selected_cell;

        // Mark the cell as visited
        selected_cell->passed = true;

        printf("Starting position initialized: (%d, %d)\n", 
               selected_cell->coord.column, selected_cell->coord.row);
    } else {
        fprintf(stderr, "Error: no accessible cell found in the maze\n");
    }

    // Free temporary memory
    free(accessible_cells);

    // Postcondition verification (axioms)
    if (selected_cell != NULL) {
        assert(selected_cell->coord.row < (unsigned int)maze->height);
        assert(selected_cell->coord.column < (unsigned int)maze->width);
        assert(maze->current_Pos == selected_cell);
        assert(selected_cell->passed == true);
    }

    return selected_cell;
}
