#ifndef MAZE_GENERATION_H
#define MAZE_GENERATION_H

#include <stdbool.h>

typedef struct s_coord {
    unsigned int column;
    unsigned int row;
} Coord;

typedef struct s_cell {
    short north;
    short south;
    short west;
    short east;
    bool passed;
    Coord coord;
} Cell;


typedef struct s_matrix {
    Cell** matrix;
    Cell* current_Pos;
    int height;
    int width;
} Maze;

// Node structure for the linked list path
typedef struct Node {
    Cell* cell;
    struct Node* next;
} Node;


void add_horizontal_wall(Maze* maze, int row, int col_start, int col_end); 
void add_vertical_wall(Maze* maze, int col, int row_start, int row_end);
void divide_recursive(Maze* maze, int row_start, int row_end, int col_start, int col_end);
void generate_maze_walls(Maze* maze);
Cell get_cell(Maze* maze, Coord xy);
Coord get_coord(Cell cell);
Cell get_pos_current(Maze* maze);


#endif
