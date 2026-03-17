#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "create_maze.h"
#include "destroy_maze.h"
#include "maze_generation.h"
#include "start_position_init.h"
#include "search_exit.h"
#include "print_maze.h"

int main(int argc, char *argv[]) {
    int width, height;
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <width> <height>\n", argv[0]);
        return 1;
    }
    width = atoi(argv[1]);
    height = atoi(argv[2]);
    if (width <= 0 || height <= 0) {
        fprintf(stderr, "❌ Error: Maze dimensions must be positive!\n");
        return 1;
    }

    Maze *maze = create_maze(height, width);
    if (!maze) {
        fprintf(stderr, "❌ Error: Maze creation failed!\n");
        return 1;
    }

    generate_maze_walls(maze);
    Cell *start = start_position_init(maze);
    if (!start) {
        fprintf(stderr, "❌ Error: Could not initialize start position!\n");
        destroy_maze(maze);
        return 1;
    }


    Node *path = search_exit(maze, start);
    if (!path) {
        fprintf(stderr, "❌ Error: No path to exit found!\n");
        destroy_maze(maze);
        return 1;
    }
    printf("Exit found!!!");

    free_path(path); 
    // Free path if needed (depends on your implementation)
    destroy_maze(maze);
    return 0;
}
