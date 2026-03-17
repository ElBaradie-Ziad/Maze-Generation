#include "print_maze.h"
#include <stdio.h>
#include <stdlib.h>

// ANSI Color codes for terminal output
#define COLOR_RESET     "\033[0m"
#define COLOR_RED       "\033[31m"      // For Exit (E)
#define COLOR_GREEN     "\033[32m"      // For Start (S)
#define COLOR_BLUE      "\033[34m"      // For Path (*)
#define COLOR_YELLOW    "\033[33m"      // Alternative option
#define COLOR_MAGENTA   "\033[35m"      // Alternative option
#define COLOR_CYAN      "\033[36m"      // Alternative option
#define COLOR_BRIGHT_RED    "\033[91m"  // Bright red for Exit
#define COLOR_BRIGHT_GREEN  "\033[92m"  // Bright green for Start
#define COLOR_BRIGHT_BLUE   "\033[94m"  // Bright blue for Path

/*
 * Helper function to check if a coordinate is in the solution path
 */
static bool is_in_path(Node* path, unsigned int row, unsigned int col) {
    Node* current = path;
    while (current != NULL) {
        if (current->cell != NULL && 
            current->cell->coord.row == row && 
            current->cell->coord.column == col) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void print_maze(Maze* maze) {
    if (maze == NULL || maze->matrix == NULL) {
        printf("Error: Invalid maze\n");
        return;
    }

    if (maze->height <= 0 || maze->width <= 0) {
        printf("Error: Invalid maze dimensions\n");
        return;
    }

    printf("Maze (%dx%d) - Exit at bottom-right corner:\n", maze->width, maze->height);
    printf("Legend: ' ' = passage, '#' = wall, ");
    printf("%s'E'%s = exit, ", COLOR_BRIGHT_RED, COLOR_RESET);
    printf("%s'S'%s = start\n\n", COLOR_BRIGHT_GREEN, COLOR_RESET);

    // Print top border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");

    // Print each row
    for (int i = 0; i < maze->height; i++) {
        // Print left border and cell contents
        printf("|");

        for (int j = 0; j < maze->width; j++) {
            Cell* cell = &maze->matrix[i][j];

            // Determine what to display in the cell
            char cell_char = ' ';
            const char* color_start = "";
            const char* color_end = "";

            // Mark exit position (bottom-right corner) - BRIGHT RED
            if (i == maze->height - 1 && j == maze->width - 1) {
                cell_char = 'E';
                color_start = COLOR_BRIGHT_RED;
                color_end = COLOR_RESET;
            }
            // Mark start position if it exists - BRIGHT GREEN
            else if (maze->current_Pos != NULL && 
                     maze->current_Pos->coord.row == (unsigned int)i && 
                     maze->current_Pos->coord.column == (unsigned int)j) {
                cell_char = 'S';
                color_start = COLOR_BRIGHT_GREEN;
                color_end = COLOR_RESET;
            }
            // Regular passage
            else {
                cell_char = ' ';
            }

            printf(" %s%c%s", color_start, cell_char, color_end);

            // Print vertical wall on the right (east wall)
            if (j < maze->width - 1) {
                if (cell->east == 0) {  // Wall
                    printf("|");
                } else {  // Passage
                    printf(" ");
                }
            }
        }

        printf("|\n");

        // Print horizontal walls (south walls) - except for last row
        if (i < maze->height - 1) {
            printf("+");
            for (int j = 0; j < maze->width; j++) {
                Cell* cell = &maze->matrix[i][j];

                if (cell->south == 0) {  // Wall below
                    printf("--");
                } else {  // Passage below
                    printf("  ");
                }
                printf("+");
            }
            printf("\n");
        }
    }

    // Print bottom border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");
}

void print_maze_with_path(Maze* maze, Node* path) {
    if (maze == NULL || maze->matrix == NULL) {
        printf("Error: Invalid maze\n");
        return;
    }

    if (maze->height <= 0 || maze->width <= 0) {
        printf("Error: Invalid maze dimensions\n");
        return;
    }

    printf("Maze (%dx%d) with solution path:\n", maze->width, maze->height);
    printf("Legend: ' ' = passage, '#' = wall, ");
    printf("%s'E'%s = exit, ", COLOR_BRIGHT_RED, COLOR_RESET);
    printf("%s'S'%s = start, ", COLOR_BRIGHT_GREEN, COLOR_RESET);
    printf("%s'*'%s = path\n\n", COLOR_BRIGHT_BLUE, COLOR_RESET);

    // Print top border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");

    // Print each row
    for (int i = 0; i < maze->height; i++) {
        // Print left border and cell contents
        printf("|");

        for (int j = 0; j < maze->width; j++) {
            Cell* cell = &maze->matrix[i][j];

            // Determine what to display in the cell
            char cell_char = ' ';
            const char* color_start = "";
            const char* color_end = "";

            // Mark exit position (bottom-right corner) - BRIGHT RED
            if (i == maze->height - 1 && j == maze->width - 1) {
                cell_char = 'E';
                color_start = COLOR_BRIGHT_RED;
                color_end = COLOR_RESET;
            }
            // Mark start position if it exists - BRIGHT GREEN
            else if (maze->current_Pos != NULL && 
                     maze->current_Pos->coord.row == (unsigned int)i && 
                     maze->current_Pos->coord.column == (unsigned int)j) {
                cell_char = 'S';
                color_start = COLOR_BRIGHT_GREEN;
                color_end = COLOR_RESET;
            }
            // Mark path cells - BRIGHT BLUE
            else if (path != NULL && is_in_path(path, (unsigned int)i, (unsigned int)j)) {
                cell_char = '*';
                color_start = COLOR_BRIGHT_BLUE;
                color_end = COLOR_RESET;
            }
            // Regular passage
            else {
                cell_char = ' ';
            }

            printf(" %s%c%s", color_start, cell_char, color_end);

            // Print vertical wall on the right (east wall)
            if (j < maze->width - 1) {
                if (cell->east == 0) {  // Wall
                    printf("|");
                } else {  // Passage
                    printf(" ");
                }
            }
        }

        printf("|\n");

        // Print horizontal walls (south walls) - except for last row
        if (i < maze->height - 1) {
            printf("+");
            for (int j = 0; j < maze->width; j++) {
                Cell* cell = &maze->matrix[i][j];

                if (cell->south == 0) {  // Wall below
                    printf("--");
                } else {  // Passage below
                    printf("  ");
                }
                printf("+");
            }
            printf("\n");
        }
    }

    // Print bottom border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");

    // Print path statistics with colors
    if (path != NULL) {
        int path_length = 0;
        Node* current = path;
        while (current != NULL) {
            path_length++;
            current = current->next;
        }
        printf("\n%sSolution path length: %d steps%s\n", 
               COLOR_BRIGHT_BLUE, path_length, COLOR_RESET);
    } else {
        printf("\nNo solution path provided.\n");
    }
}

// New function: Print maze without colors (for terminals that don't support colors)
void print_maze_no_color(Maze* maze) {
    if (maze == NULL || maze->matrix == NULL) {
        printf("Error: Invalid maze\n");
        return;
    }

    if (maze->height <= 0 || maze->width <= 0) {
        printf("Error: Invalid maze dimensions\n");
        return;
    }

    printf("Maze (%dx%d) - Exit at bottom-right corner:\n", maze->width, maze->height);
    printf("Legend: ' ' = passage, 'E' = exit, 'S' = start\n\n");

    // Print top border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");

    // Print each row
    for (int i = 0; i < maze->height; i++) {
        // Print left border and cell contents
        printf("|");

        for (int j = 0; j < maze->width; j++) {
            Cell* cell = &maze->matrix[i][j];

            // Determine what to display in the cell
            char cell_char = ' ';

            // Mark exit position (bottom-right corner)
            if (i == maze->height - 1 && j == maze->width - 1) {
                cell_char = 'E';
            }
            // Mark start position if it exists
            else if (maze->current_Pos != NULL && 
                     maze->current_Pos->coord.row == (unsigned int)i && 
                     maze->current_Pos->coord.column == (unsigned int)j) {
                cell_char = 'S';
            }
            // Regular passage
            else {
                cell_char = ' ';
            }

            printf(" %c", cell_char);

            // Print vertical wall on the right (east wall)
            if (j < maze->width - 1) {
                if (cell->east == 0) {  // Wall
                    printf("|");
                } else {  // Passage
                    printf(" ");
                }
            }
        }

        printf("|\n");

        // Print horizontal walls (south walls) - except for last row
        if (i < maze->height - 1) {
            printf("+");
            for (int j = 0; j < maze->width; j++) {
                Cell* cell = &maze->matrix[i][j];

                if (cell->south == 0) {  // Wall below
                    printf("--");
                } else {  // Passage below
                    printf("  ");
                }
                printf("+");
            }
            printf("\n");
        }
    }

    // Print bottom border
    printf("+");
    for (int j = 0; j < maze->width; j++) {
        printf("--+");
    }
    printf("\n");
}
