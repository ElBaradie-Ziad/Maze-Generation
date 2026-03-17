#ifndef VALID_NEIGHBORS_H
#define VALID_NEIGHBORS_H
#include <stdbool.h>
#include "maze_generation.h"


/**
 * FUNCTION: getValidNeighbor
 * 
 * DESCRIPTION:
 * Returns the first valid neighbor of the current cell in the maze.
 * The function checks neighboring cells in the following priority order:
 * North, East, West, South. A neighbor is considered valid if it is 
 * accessible (direction value == 1) and has not been visited yet.
 * 
 * PARAMETERS:
 * @param maze    : Pointer to the Maze structure (initialized maze)
 * @param current : Pointer to the current Cell from which neighbors are checked
 * 
 * PRECONDITIONS:
 * - maze != NULL
 * - maze->matrix != NULL
 * - current != NULL
 * - The maze must be properly initialized with cells and directional values
 * 
 * AXIOMS/POSTCONDITIONS:
 * - Returns a pointer to the first valid neighboring cell found
 * - The returned cell has not been visited yet
 * - No modification is done to the maze or cell state (visited flag remains unchanged)
 * 
 * RETURN VALUE:
 * @return Cell* : Pointer to the first valid neighboring cell
 *                 NULL if no valid neighbor exists
 */



Cell* getValidNeighbor(Maze* maze, Cell* current);



#endif 