#ifndef START_POSITION_INIT_H
#define START_POSITION_INIT_H

#include <stdbool.h>
#include "maze_generation.h"



/*
 * FUNCTION: start_position_init
 * 
 * DESCRIPTION:
 * Initializes a valid starting position in the maze.
 * Since the maze has multiple possible entry points through trap doors in the palace,
 * this function selects a random accessible cell as the starting position.
 * 
 * PARAMETERS:
 * @param maze : Pointer to the Maze structure (initialized maze)
 * 
 * PRECONDITIONS:
 * - maze != NULL
 * - maze->matrix != NULL
 * - maze->height > 0 && maze->width > 0
 * - The maze must be properly generated (valid structure)
 * 
 * AXIOMS/POSTCONDITIONS:
 * - Returns a pointer to a valid maze cell
 * - The returned cell is accessible (not a wall)
 * - maze->current_Pos is updated with the selected position
 * - The selected cell has coordinates consistent with its position in the matrix
 * 
 * RETURN VALUE:
 * @return Cell* : Pointer to the selected starting cell
 *                 NULL in case of error or unmet preconditions
 */

Cell* start_position_init(Maze* maze);

#endif // START_POSITION_INIT_H
