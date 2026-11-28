/*
 * GlobalMaze.cpp
 * 
 * Instantiates the global variables and implements the map downloading feature.
 * Strict Data-Only file: NO hardware calls allowed here.
 */

#include "GlobalMaze.h"
#include <stdio.h> // For printf
#include <stdbool.h>

// Instantiate the global memory array
Cell maze[MAZE_SIZE][MAZE_SIZE];

// The mouse always starts at (0,0) facing North
int robotX = 0;
int robotY = 0;
Orientation robotFacing = NORTH;

const int dx[4] = {0, 1, 0, -1}; 
const int dy[4] = {1, 0, -1, 0}; 

// ======================================================================
// --- MAZE DOWNLOADER ---
// Prints an ASCII representation of the 16x16 maze over standard output.
// ======================================================================
/**
 * @brief Prints the maze showing only walls, without visited info.
 *        Output format matches typical micromouse maze files.
 */
void printMazeWalls(void) {
    printf("\r\n--- MAZE WALLS ONLY ---\r\n");
    
    // Top border
    for (int x = 0; x < MAZE_SIZE; x++) {
        printf("o---");
    }
    printf("o\r\n");

    // For each row from top (y = MAZE_SIZE-1) down to 0
    for (int y = MAZE_SIZE - 1; y >= 0; y--) {
        // Vertical walls (West side) and cell interior
        for (int x = 0; x < MAZE_SIZE; x++) {
            // West wall (or left border)
            if (maze[x][y].walls[WEST] || x == 0) {
                printf("|");
            } else {
                printf(" ");
            }
            // Cell interior (always three spaces)
            printf("   ");
        }
        // Rightmost border
        printf("|\r\n");

        // Horizontal walls (South) and posts
        for (int x = 0; x < MAZE_SIZE; x++) {
            printf("o");
            if (maze[x][y].walls[SOUTH] || y == 0) {
                printf("---");
            } else {
                printf("   ");
            }
        }
        printf("o\r\n");
    }
    printf("--- END WALLS ---\r\n\r\n");
}


/**
 * @brief Mark the shortest path on the maze using the distance values.
 *        Assumes dist values have been set by the algortihm (e.g. floodfill).
 *        This is a helper function for printMazeExplored() to overlay the path.
 */
static void markShortestPath(bool pathMap[MAZE_SIZE][MAZE_SIZE]) {
    // Find goal cell(s) – typically center 4 cells with dist == 0
    // For simplicity, find any cell with dist == 0 as goal.
    int goalX = -1, goalY = -1;
    for (int x = 0; x < MAZE_SIZE; x++) {
        for (int y = 0; y < MAZE_SIZE; y++) {
            if (maze[x][y].dist == 0) {
                goalX = x; goalY = y;
                break;
            }
        }
        if (goalX != -1) break;
    }
    if (goalX == -1) return;  // No goal set

    // Trace from start (0,0) to goal using steepest descent
    int curX = 0, curY = 0;
    while (!(curX == goalX && curY == goalY)) {
        pathMap[curX][curY] = true;
        
        int bestDir = -1;
        int bestDist = maze[curX][curY].dist;
        
        // Check all four neighbors for a smaller dist and no wall
        for (int dir = 0; dir < 4; dir++) {
            int nx = curX + dx[dir];
            int ny = curY + dy[dir];
            if (nx < 0 || nx >= MAZE_SIZE || ny < 0 || ny >= MAZE_SIZE) continue;
            if (maze[curX][curY].walls[dir]) continue;  // wall blocks
            
            if (maze[nx][ny].dist < bestDist) {
                bestDist = maze[nx][ny].dist;
                bestDir = dir;
            }
        }
        if (bestDir == -1) break;  // stuck – shouldn't happen
        curX += dx[bestDir];
        curY += dy[bestDir];
    }
    pathMap[goalX][goalY] = true;  // mark goal as well
}

/**
 * @brief Prints the maze with visited cells and the shortest path highlighted.
 */
void printMazeExplored(void) {
    // First, compute the shortest path overlay
    bool pathMap[MAZE_SIZE][MAZE_SIZE] = {false};
    markShortestPath(pathMap);

    printf("\r\n--- MAZE EXPLORED (Visited + Shortest Path) ---\r\n");
    
    // Top border
    for (int x = 0; x < MAZE_SIZE; x++) printf("o---");
    printf("o\r\n");

    for (int y = MAZE_SIZE - 1; y >= 0; y--) {
        // Row with vertical walls and cell contents
        for (int x = 0; x < MAZE_SIZE; x++) {
            // West wall
            if (maze[x][y].walls[WEST] || x == 0) printf("|");
            else printf(" ");
            
            // Cell content
            if (pathMap[x][y]) {
                printf(" # ");   // Shortest path
            } else if (maze[x][y].physically_visited) {
                printf(" * ");   // Visited
            } else {
                printf("   ");   // Unexplored
            }
        }
        printf("|\r\n");
        
        // Horizontal walls
        for (int x = 0; x < MAZE_SIZE; x++) {
            printf("o");
            if (maze[x][y].walls[SOUTH] || y == 0) printf("---");
            else printf("   ");
        }
        printf("o\r\n");
    }
    printf("--- END EXPLORED ---\r\n\r\n");
}