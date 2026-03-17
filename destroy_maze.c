#include "maze_generation.h"
#include "destroy_maze.h"
#include <stdlib.h>


void free_path(Node* path) {
    while (path) {
        Node* tmp = path;
        path = path->next;
        free(tmp);
    }
}

void destroy_maze(Maze* m) {
    if (!m) return;
    free(m->matrix[0]);
    free(m->matrix);
    free(m);
    // Do not free(maze) here unless maze itself was malloc'ed, which is usually the caller's job.
}

