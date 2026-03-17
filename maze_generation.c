#include "maze_generation.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

// Maze algorithm generation
// 1) When the maze is generated, each cell has 4 neighbors, all marked as unvisited with a wall between them
// 2) After the initialisation of each cell and the border walls, the create_maze function creates a random cell to start our path to the exit. The exit is always generated in the right bottom corner
// 3) It passes the Maze m, the column (x), and the row (y) to the generate_maze function that returns void
// 4) The generate_lab function takes the starting position, and shuffles the directions
// 5) One by one, it visits its neighbors, verifying if its unvisited and setting a possible path between or keeping the wall if already visited. If it finds an unvisited neighbor, it calls itself recursively and starts from the previous step.
// 6) This algorithm ensures: no cell is missed, every cell has at least one non-wall neighbor and that there is only one possible path to the exit


// Add a horizontal wall with one passage
void add_horizontal_wall(Maze* maze, int row, int col_start, int col_end) {
    // Choose random position for the door
    int door = col_start + rand() % (col_end - col_start);
    
    for (int j = col_start; j < col_end; j++) {
        if (j != door && row > 0 && row < maze->height) {
            // Add wall between row-1 and row
            maze->matrix[row - 1][j].south = 0;
            maze->matrix[row][j].north = 0;
        }
    }
}

// Add a vertical wall with one passage
void add_vertical_wall(Maze* maze, int col, int row_start, int row_end) {
    // Choose random position for the door
    int door = row_start + rand() % (row_end - row_start);
    
    for (int i = row_start; i < row_end; i++) {
        if (i != door && col > 0 && col < maze->width) {
            // Add wall between col-1 and col
            maze->matrix[i][col - 1].east = 0;
            maze->matrix[i][col].west = 0;
        }
    }
}

// Recursive division helper
void divide_recursive(Maze* maze, int row_start, int row_end, int col_start, int col_end, int depth) {
    if (depth > 512) return; // limite de sécurité
    int height = row_end - row_start;
    int width = col_end - col_start;
    if (height <= 1 || width <= 1) return;

    bool horizontal = (height > width) ? true : (width > height ? false : rand() % 2);

    if (horizontal) {
        int wall_row = row_start + 1 + rand() % (height - 1);
        add_horizontal_wall(maze, wall_row, col_start, col_end);
        divide_recursive(maze, row_start, wall_row, col_start, col_end, depth + 1);
        divide_recursive(maze, wall_row, row_end, col_start, col_end, depth + 1);
    } else {
        int wall_col = col_start + 1 + rand() % (width - 1);
        add_vertical_wall(maze, wall_col, row_start, row_end);
        divide_recursive(maze, row_start, row_end, col_start, wall_col, depth + 1);
        divide_recursive(maze, row_start, row_end, wall_col, col_end, depth + 1);
    }
}

void generate_maze_walls(Maze* maze) {
    for (int i = 0; i < maze->height; i++) {
        for (int j = 0; j < maze->width; j++) {
            Cell* c = &maze->matrix[i][j];
            c->north = (i == 0) ? 0 : 1;
            c->south = (i == maze->height - 1) ? 0 : 1;
            c->west  = (j == 0) ? 0 : 1;
            c->east  = (j == maze->width - 1) ? 0 : 1;
        }
    }
    divide_recursive(maze, 0, maze->height, 0, maze->width, 0);
}


/* 

 The fonction of the get_cell helps 
 to get a cell from the maze given
  its coordinates and returns an invalid cell if the coordinates are out of bounds
      

*/
Cell get_cell(Maze* maze, Coord xy) 
{
    if (xy.column >= (unsigned int)maze->width || xy.row >= (unsigned int)maze->height) //if Out of limits
    {
        Cell invalid_cell = {0};  
        return invalid_cell;
    }

    return maze->matrix[xy.row][xy.column];//
}

/* 
 The get_coord function returns the coordinates of a given cell
*/

Coord get_coord(Cell cell) 
{
    return cell.coord;
}
/* 
The get_pos_current function
 returns the current position of the maze   
    as a Cell structure. If the maze or current position is NULL,
    it returns an invalid cell.
*/


Cell get_pos_current(Maze* maze) {
    if (maze == NULL || maze->current_Pos == NULL) 
    {
        
        Cell invalid_cell = {
            .coord = {0, 0},
            .north = -1,
            .south = -1,
            .west = -1,
            .east = -1,
            .passed = false
        };
        return invalid_cell;
    }

    return *(maze->current_Pos);  
}

