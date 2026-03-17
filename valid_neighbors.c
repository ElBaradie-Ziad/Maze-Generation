#include "valid_neighbors.h"
#include <stdlib.h>
#include <time.h>




Cell* getValidNeighbor(Maze* maze, Cell* current) {
    unsigned int col = current->coord.column;
    unsigned int row = current->coord.row;

    // North
    if (current->north == 1) {
        Cell* northCell = &maze->matrix[row - 1][col];
        if (!northCell->passed) return northCell;
    }

    // East
    if (current->east == 1) {
        Cell* eastCell = &maze->matrix[row][col + 1];
        if (!eastCell->passed) return eastCell;
    }

    // West
    if (current->west == 1) {
        Cell* westCell = &maze->matrix[row][col - 1];
        if (!westCell->passed) return westCell;
    }

    // South
    if (current->south == 1) {
        Cell* southCell = &maze->matrix[row + 1][col];
        if (!southCell->passed) return southCell;
    }

    // No valid neighbors found
    return NULL;
}


