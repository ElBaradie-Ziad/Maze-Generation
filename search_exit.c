#include "search_exit.h"
#include <stdlib.h>
#include <stdbool.h>

// Stack structure used to store cells during path search
typedef struct Stack {
    Cell* cell;
    struct Stack* next;
    Cell* parent;  // Keep a direct pointer to the parent cell
} Stack;

// Push a cell onto the stack
static inline void push(Stack** top, Cell* cell, Cell* parent) {
    Stack* new_node = (Stack*)malloc(sizeof(Stack));
    if (!new_node) return;
    new_node->cell = cell;
    new_node->parent = parent;
    new_node->next = *top;
    *top = new_node;
}

// Pop a cell from the stack
static inline Stack* pop(Stack** top) {
    if (*top == NULL) return NULL;
    Stack* temp = *top;
    *top = temp->next;
    return temp;
}

// Check if the stack is empty
static inline bool is_empty(Stack* top) {
    return top == NULL;
}

/*
 * Optimized version of search_exit:
 * - Iterative (avoids recursion)
 * - Prevents large 2D array allocations
 * - Uses a stack to explore the maze and a map to track parents
 */
Node* search_exit(Maze* maze, Cell* start) {
    if (!maze || !start) return NULL;

    Stack* stack = NULL;
    push(&stack, start, NULL);
    start->passed = true;

    // Temporary array to store the parent of each cell
    Cell** parent_map = calloc(maze->height * maze->width, sizeof(Cell*));
    if (!parent_map) return NULL;

    // Movement vectors: N, S, W, E
    int dx[4] = { 0, 0, -1, 1 };
    int dy[4] = { -1, 1, 0, 0 };

    // Depth-first search using a stack
    while (!is_empty(stack)) {
        Stack* current_node = pop(&stack);
        Cell* current = current_node->cell;
        Cell* parent = current_node->parent;
        free(current_node);

        // Store the parent cell for later path reconstruction
        parent_map[current->coord.row * maze->width + current->coord.column] = parent;

        // Check if we have reached the exit (bottom-right corner)
        if (current->coord.column == (unsigned int)(maze->width - 1) &&
            current->coord.row == (unsigned int)(maze->height - 1)) {

            // Reconstruct the path as a linked list
            Node* path = NULL;
            Cell* c = current;
            while (c != NULL) {
                Node* node = malloc(sizeof(Node));
                node->cell = c;
                node->next = path;
                path = node;
                c = parent_map[c->coord.row * maze->width + c->coord.column];
            }

            free(parent_map);

            // Empty any remaining stack elements
            while (!is_empty(stack)) {
                Stack* tmp = pop(&stack);
                free(tmp);
            }

            return path; // Return the complete path from start to exit
        }

        // Check all four directions (North, South, West, East)
        int walls[4] = { current->north, current->south, current->west, current->east };

        for (int i = 0; i < 4; i++) {
            if (walls[i] == 1) { // Open passage
                int nx = (int)current->coord.column + dx[i];
                int ny = (int)current->coord.row + dy[i];

                // Check maze boundaries
                if (nx >= 0 && ny >= 0 && nx < maze->width && ny < maze->height) {
                    Cell* neighbor = &maze->matrix[ny][nx];
                    if (!neighbor->passed) {
                        neighbor->passed = true;
                        push(&stack, neighbor, current);
                    }
                }
            }
        }
    }

    // No path found
    free(parent_map);
    return NULL;
}
