/*
 * modified_floodfill.cpp
 * 
 * CORE SEARCH ALGORITHM (Run 1)
 * Uses a Queue-based Localized Floodfill. Instead of recalculating the entire 
 * maze when a wall is found, it only updates the "ripple effect" of cells 
 * whose distances were broken by that specific wall. Highly CPU efficient.
 */

#include "GlobalMaze.h"
#include "HardwareAPI.h"
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

enum Phase { SEARCH_GOAL, SEARCH_START, DONE };

// ======================================================================
// --- STATIC HELPER FUNCTIONS ---
// ======================================================================

// GLOBAL FLOODFILL: Used ONLY when the target completely changes (Center -> Start).
static void globalFloodfill(const vector<pair<int, int>>& targets) {
    // Reset all distances to "infinity" (255)
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) maze[i][j].dist = 255;
    }

    queue<pair<int, int>> q;
    
    // Set target cells to 0 and queue them
    for (auto& t : targets) {
        maze[t.first][t.second].dist = 0;
        q.push(t);
    }

    // Ripple out distances (Breadth-First Search)
    while (!q.empty()) {
        auto curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            if (!maze[curr.first][curr.second].walls[i]) {
                int nx = curr.first + dx[i];
                int ny = curr.second + dy[i];

                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    if (maze[nx][ny].dist == 255) {
                        maze[nx][ny].dist = maze[curr.first][curr.second].dist + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
}

// LOCAL UPDATE: The secret sauce for speed. 
// Only recalculates cells whose distances are broken by a newly discovered wall.
static void localUpdate(queue<pair<int, int>>& q, const vector<pair<int, int>>& targets) {
    while (!q.empty()) {
        auto curr = q.front();
        q.pop();
        int cx = curr.first;
        int cy = curr.second;

        // Skip target cells; their distance is permanently locked at 0
        bool isTarget = false;
        for (auto& t : targets) {
            if (cx == t.first && cy == t.second) { isTarget = true; break; }
        }
        if (isTarget) continue;

        // Look at open neighbors and find the lowest distance
        int minDist = 255;
        for (int i = 0; i < 4; i++) {
            if (!maze[cx][cy].walls[i]) {
                int nx = cx + dx[i];
                int ny = cy + dy[i];
                
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    minDist = min(minDist, maze[nx][ny].dist);
                }
            }
        }

        // A cell's distance MUST equal (min_neighbor_distance + 1). 
        int newDist = (minDist == 255) ? 255 : minDist + 1;

        // If the rule is broken, update this cell and queue its accessible neighbors
        if (maze[cx][cy].dist != newDist) {
            maze[cx][cy].dist = newDist;
            
            for (int i = 0; i < 4; i++) {
                if (!maze[cx][cy].walls[i]) {
                    int nx = cx + dx[i];
                    int ny = cy + dy[i];
                    if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
}

// Translates relative sensor data to absolute map walls and queues affected cells
static void markWall(int x, int y, int d, queue<pair<int, int>>& updateQueue) {
    if (!maze[x][y].walls[d]) { // Only process if it's a completely new wall
        maze[x][y].walls[d] = true;
        updateQueue.push({x, y});   // Queue current cell for distance check

        // Walls have two sides. Update the neighbor's shared wall too!
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
            maze[nx][ny].walls[(d + 2) % 4] = true;
            updateQueue.push({nx, ny}); // Queue neighbor for distance check
        }
    }
}

// ======================================================================
// --- MAIN ENTRY POINT ---
// ======================================================================

void runModifiedFloodfill(bool returnHome) {
    API::log("EXECUTION: Modified Floodfill Search");

    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    
    Phase currentPhase = SEARCH_GOAL;

    // Initial map calculation assuming an empty maze
    globalFloodfill(centerGoals);

    while (currentPhase != DONE) {
        
        maze[robotX][robotY].physically_visited = true;
        queue<pair<int, int>> updateQueue;

        // --- 1. SENSING PHASE ---
        int absFront = robotFacing;
        int absRight = (robotFacing + 1) % 4;
        int absLeft  = (robotFacing + 3) % 4;

        if (API::wallFront()) markWall(robotX, robotY, absFront, updateQueue);
        if (API::wallRight()) markWall(robotX, robotY, absRight, updateQueue);
        if (API::wallLeft())  markWall(robotX, robotY, absLeft, updateQueue);
        
        // If new walls were found, trigger the localized rapid update
        if (!updateQueue.empty()) {
            vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
            localUpdate(updateQueue, currentTargets);
        }

        // --- 2. PHASE TRANSITIONS ---
        // If we reached our current target (distance is 0)
        if (maze[robotX][robotY].dist == 0) {
            if (currentPhase == SEARCH_GOAL) {
                API::log("Center reached! Calculating route back to Start.");
                if (returnHome) {
                    currentPhase = SEARCH_START;
                    globalFloodfill(startGoal);
                    continue; // Skip movement this tick, loop will recalculate
                } else {
                    currentPhase = DONE;
                    break;
                }
            } 
            else if (currentPhase == SEARCH_START) {
                API::log("Returned to Start! Floodfill Complete.");
                currentPhase = DONE;
                break;
            }
        }

        // --- 3. MOVEMENT LOGIC ---
        int bestDir = -1;
        int minDist = 255;
        int leastTurnsCost = 1000;

        // Evaluate all 4 adjacent cells
        for (int i = 0; i < 4; i++) {
            if (!maze[robotX][robotY].walls[i]) {
                int nx = robotX + dx[i];
                int ny = robotY + dy[i];
                
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    int cellDist = maze[nx][ny].dist;
                    
                    // TIE-BREAKER LOGIC (Pseudo-Weighted routing):
                    // Prefer going strictly downhill in distance.
                    if (cellDist < maze[robotX][robotY].dist) {
                        
                        // If multiple cells have the same distance, pick the one that doesn't require a turn.
                        int turnCost = (i == robotFacing) ? 0 : 1; 
                        
                        if (cellDist < minDist || (cellDist == minDist && turnCost < leastTurnsCost)) {
                            minDist = cellDist;
                            leastTurnsCost = turnCost;
                            bestDir = i;
                        }
                    }
                }
            }
        }

        // --- 4. EXECUTE MOVEMENT ---
        if (bestDir != -1) {
            turnToFace(static_cast<Orientation>(bestDir));
            API::moveForward();
            
            // Update internal coordinates
            robotX += dx[bestDir];
            robotY += dy[bestDir];
        } else {
            // Failsafe: Dead end reached or trapped. 
            // Turn around, but don't move yet so the loop can re-evaluate safely.
            turnToFace(static_cast<Orientation>((robotFacing + 2) % 4));
        }
    }
}