#ifndef DESTROY_MAZE_H
#define DESTROY_MAZE_H

#include "maze_generation.h"
#include <stdlib.h>



void free_path(Node* path);
void destroy_maze(Maze* maze);


/*
 * FUNCTION: destroy_maze
 * 
 * DESCRIPTION:
 * Frees all dynamically allocated memory associated with a Maze structure, 
 * including the matrix array and each row of cells. 
 * After this function is called, the matrix and its contents are safely deallocated,
 * and the maze's internal pointers are set to NULL to prevent accidental reuse.
 * 
 * PARAMETERS:
 * @param maze : Pointer to the Maze structure to be destroyed
 * 
 * PRECONDITIONS:
 * - maze != NULL (function will safely do nothing if maze is NULL)
 * - maze->matrix != NULL (function will safely do nothing if matrix is NULL)
 * - maze->height > 0 && maze->width > 0
 * - Each maze->matrix[i] points to a dynamically allocated array of Cell (for i in 0..height-1)
 * - None of the pointers to be freed have already been deallocated elsewhere
 * 
 * AXIOMS/POSTCONDITIONS:
 * - All memory allocated for maze->matrix and each maze->matrix[i] is freed
 * - maze->matrix and maze->current_Pos are set to NULL
 * - No memory leaks result from freeing the maze structure itself
 * - The Maze structure must not be used after being destroyed unless re-initialized
 * 
 * RETURN VALUE:
 * @return void
 */



#endif
