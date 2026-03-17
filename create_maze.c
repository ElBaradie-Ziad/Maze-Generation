#include "maze_generation.h"
#include <stdlib.h>
#include <stdio.h>
#include "maze_generation.h"
#include <stdlib.h>

Maze* create_maze(int height, int width) {
    if (height <= 0 || width <= 0) return NULL;

    Maze* m = malloc(sizeof(Maze));
    if (!m) return NULL;

    m->height = height;
    m->width = width;
    m->current_Pos = NULL;

    
    Cell* cells = malloc(height * width * sizeof(Cell));
    if (!cells) {
        free(m);
        return NULL;
    }

    
    m->matrix = malloc(height * sizeof(Cell*));
    if (!m->matrix) {
        free(cells);
        free(m);
        return NULL;
    }
    for (int i = 0; i < height; i++) {
        m->matrix[i] = cells + (i * width);
    }

    
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            Cell* c = &m->matrix[row][col];
            c->coord.row = row;
            c->coord.column = col;
            c->passed = false;
            c->north = (row == 0) ? -1 : 0;
            c->south = (row == height - 1) ? -1 : 0;
            c->west  = (col == 0) ? -1 : 0;
            c->east  = (col == width - 1) ? -1 : 0;
        }
    }

    return m;
}


