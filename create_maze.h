#ifndef CREATE_MAZE_H
#define CREATE_MAZE_H

#include "maze_generation.h"

/*
 * FUNCTION: create_maze
 * 
 * DESCRIPTION:
 * Allocates and initializes a Maze structure with given height and width.
 * Each cell is initialized with its coordinates and walls are set according to border positions.
 * The maze matrix is allocated dynamically as a 2D array of Cells.
 * 
 * PARAMETERS:
 * @param height : The number of rows in the maze
 * @param width  : The number of columns in the maze
 * @param m      : Pointer to a Maze structure to initialize. Must not be NULL.
 * 
 * PRECONDITIONS:
 * - m != NULL
 * - height > 0
 * - width > 0
 * 
 * AXIOMS/POSTCONDITIONS:
 * - The Maze structure pointed to by m is initialized and ready to use.
 * - m->matrix points to a fully allocated and initialized 2D array of Cells.
 * - Each Cell's coordinates and wall flags are set correctly.
 * - m->current_Pos is set to NULL.
 * 
 * RETURN VALUE:
 * @return Maze* : Pointer to the initialized Maze structure (same as input param)
 *                 NULL in case of failure (e.g., memory allocation failure)
 */
Maze* create_maze(int height, int width);

#endif
