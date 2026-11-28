/*
 * GlobalMaze.h
 * 
 * Shared memory for the Micromouse. 
 * This ensures that all runs share the exact same map!
 */

#ifndef GLOBAL_MAZE_H
#define GLOBAL_MAZE_H

#include <vector>

// Absolute directions mapping to numbers
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

// Represents a single 18x18cm square in the maze
struct Cell {
    int dist;                   // Distance to the current target
    bool physically_visited;    // Has the mouse physically driven into this cell?
    bool walls[4];              // Array tracking walls: 0:North, 1:East, 2:South, 3:West
    
    // Constructor sets default values (assumes no walls until proven otherwise)
    Cell() : dist(255), physically_visited(false) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

const int MAZE_SIZE = 16;

// --- GLOBAL VARIABLES ---
// 'extern' tells the compiler these exist, but they are defined in the .cpp file.
extern Cell maze[MAZE_SIZE][MAZE_SIZE];

// The robot's persistent physical state across all runs
extern int robotX;
extern int robotY;
extern Orientation robotFacing;

// Kinematic mapping: N(+y), E(+x), S(-y), W(-x)
extern const int dx[4];
extern const int dy[4];

// Prints the maze over Serial
void printMazeWalls(void);
void printMazeExplored(void);

#endif // GLOBAL_MAZE_H