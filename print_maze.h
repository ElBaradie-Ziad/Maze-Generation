#ifndef PRINT_MAZE_H
#define PRINT_MAZE_H

#include "maze_generation.h"

/*
 * FUNCTION: print_maze
 * 
 * DESCRIPTION:
 * Displays the maze in ASCII format with colors for start and exit positions.
 * Exit (E) is displayed in bright red, Start (S) in bright green.
 * Shows the internal structure with walls (0) as visual barriers and 
 * passages (1) as open spaces. The exit (bottom-right corner) is 
 * clearly marked with a colored 'E'.
 * 
 * PARAMETERS:
 * @param maze : Pointer to the Maze structure to display
 * 
 * PRECONDITIONS:
 * - maze != NULL
 * - maze->matrix != NULL
 * - maze->height > 0 && maze->width > 0
 * 
 * AXIOMS/POSTCONDITIONS:
 * - The maze is displayed on stdout with ANSI colors
 * - Border walls (-1) are not shown as visible barriers
 * - Internal walls (0) are shown as '#' or '|' or '-'
 * - Open passages (1) are shown as spaces
 * - The exit at (width-1, height-1) is marked with bright red 'E'
 * - The current position (if set) is marked with bright green 'S'
 * 
 * RETURN VALUE:
 * void
 */
void print_maze(Maze* maze);

/*
 * FUNCTION: print_maze_with_path
 * 
 * DESCRIPTION:
 * Displays the maze with a solution path highlighted in bright blue.
 * Shows the path from start to exit using '*' characters in color.
 * Exit is red, Start is green, Path is blue.
 * 
 * PARAMETERS:
 * @param maze : Pointer to the Maze structure
 * @param path : Linked list of cells representing the solution path
 * 
 * PRECONDITIONS:
 * - maze != NULL
 * - maze->matrix != NULL
 * - path can be NULL (no path found)
 * 
 * RETURN VALUE:
 * void
 */
void print_maze_with_path(Maze* maze, Node* path);

/*
 * FUNCTION: print_maze_no_color
 * 
 * DESCRIPTION:
 * Displays the maze without colors for terminals that don't support ANSI colors.
 * Same as print_maze but without color codes.
 * 
 * PARAMETERS:
 * @param maze : Pointer to the Maze structure to display
 * 
 * RETURN VALUE:
 * void
 */
void print_maze_no_color(Maze* maze);

#endif // PRINT_MAZE_H
