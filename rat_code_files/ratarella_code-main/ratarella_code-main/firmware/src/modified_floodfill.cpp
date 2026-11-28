/*
 * modified_floodfill.cpp
 * 
 * CORE SEARCH ALGORITHM (Run 1)
 * Uses a Queue-based Localized Floodfill. Instead of recalculating the entire 
 * maze when a wall is found, it only updates the "ripple effect" of cells 
 * whose distances were broken by that specific wall. Highly CPU efficient.
 */

#include "GlobalMaze.h"
#include "controller.h"
#include "irs.h"
#include "main.h"
#include "motors.h"
#include <queue>
#include <vector>

using namespace std;

enum Phase { SEARCH_GOAL, SEARCH_START, DONE };

// --- HELPER FUNCTIONS ---

// Standard BFS to fill the maze from scratch (used for phase transitions)
static void globalFloodfill(const vector<pair<int, int>>& targets) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) maze[i][j].dist = 255;
    }
    queue<pair<int, int>> q;
    for (auto& t : targets) {
        maze[t.first][t.second].dist = 0;
        q.push(t);
    }
    while (!q.empty()) {
        pair<int, int> curr = q.front(); q.pop();
        for (int i = 0; i < 4; i++) {
            if (!maze[curr.first][curr.second].walls[i]) {
                int nx = curr.first + dx[i], ny = curr.second + dy[i];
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

// The "Modified" part: Rapidly updates the distance map only where walls changed
static void localUpdate(queue<pair<int, int>>& q, const vector<pair<int, int>>& targets) {
    while (!q.empty()) {
        pair<int, int> curr = q.front(); q.pop();
        
        // Target cells must always stay at distance 0
        bool isTarget = false;
        for (auto& t : targets) if (curr.first == t.first && curr.second == t.second) isTarget = true;
        if (isTarget) continue;

        // Find the minimum distance of accessible neighbors
        int minNeighborDist = 255;
        for (int i = 0; i < 4; i++) {
            if (!maze[curr.first][curr.second].walls[i]) {
                int nx = curr.first + dx[i], ny = curr.second + dy[i];
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    if (maze[nx][ny].dist < minNeighborDist) minNeighborDist = maze[nx][ny].dist;
                }
            }
        }

        // If current cell is no longer neighborDist + 1, update it and check its neighbors
        if (maze[curr.first][curr.second].dist != minNeighborDist + 1) {
            maze[curr.first][curr.second].dist = minNeighborDist + 1;
            for (int i = 0; i < 4; i++) {
                int nx = curr.first + dx[i], ny = curr.second + dy[i];
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    q.push({nx, ny});
                }
            }
        }
    }
}

static void markWall(int x, int y, int dir, queue<pair<int, int>>& q) {
    if (!maze[x][y].walls[dir]) {
        maze[x][y].walls[dir] = true;
        q.push({x, y});
        // Update shared wall for neighbor
        int nx = x + dx[dir], ny = y + dy[dir];
        if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
            maze[nx][ny].walls[(dir + 2) % 4] = true;
            q.push({nx, ny});
        }
    }
}

// --- MAIN LOGIC ---

void runModifiedFloodfill(bool returnHome) {
    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    Phase currentPhase = SEARCH_GOAL;

    globalFloodfill(centerGoals);

    while (currentPhase != DONE) {
        maze[robotX][robotY].physically_visited = true;
        queue<pair<int, int>> updateQueue;

        // 1. SENSING
        int f = robotFacing, r = (robotFacing + 1) % 4, l = (robotFacing + 3) % 4;
        if (readIR(IR_FRONT_LEFT) > WALL_THRESHOLD || readIR(IR_FRONT_RIGHT) > WALL_THRESHOLD) markWall(robotX, robotY, f, updateQueue);
        if (readIR(IR_RIGHT) > WALL_THRESHOLD) markWall(robotX, robotY, r, updateQueue);
        if (readIR(IR_LEFT) > WALL_THRESHOLD)  markWall(robotX, robotY, l, updateQueue);

        if (!updateQueue.empty()) {
            vector<pair<int, int>> targets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
            localUpdate(updateQueue, targets);
        }

        // 2. PHASE TRANSITION
        if (maze[robotX][robotY].dist == 0) {
            if (currentPhase == SEARCH_GOAL && returnHome) {
                currentPhase = SEARCH_START;
                globalFloodfill(startGoal);
                continue;
            } else {
                currentPhase = DONE;
                break;
            }
        }

        // 3. BEST DIRECTION DECISION
        int bestDir = -1, minDist = 255, leastTurns = 1000;
        for (int i = 0; i < 4; i++) {
            if (!maze[robotX][robotY].walls[i]) {
                int nx = robotX + dx[i], ny = robotY + dy[i];
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    int d = maze[nx][ny].dist;
                    int turnCost = (i == robotFacing) ? 0 : 1;
                    
                    // Tie-breaker: If distances are equal, prefer straight lines
                    if (d < minDist || (d == minDist && turnCost < leastTurns)) {
                        minDist = d;
                        leastTurns = turnCost;
                        bestDir = i;
                    }
                }
            }
        }

        // 4. EXECUTION
        // 4. EXECUTION & FAILSAFES
        if (bestDir != -1 && minDist != 255) {
            int turnDiff = (bestDir - robotFacing + 4) % 4;
            
            // STRICTLY Point Turns for Exploration to guarantee IR alignment
            if (turnDiff == 1) { 
                turn(1);  // 90 deg right
            } else if (turnDiff == 3) { 
                turn(-1); // 90 deg left (assuming your turn function takes negatives)
            } else if (turnDiff == 2) { 
                turn(2);  // 180 deg U-turn
            }

            // Now that we are squared up, move exactly one cell forward
            move(1);

            robotFacing = static_cast<Orientation>(bestDir);
            robotX += dx[bestDir]; 
            robotY += dy[bestDir];
            
        } else {
            // CRITICAL FAILSAFE: The maze is unsolvable or we mapped a ghost wall.
            // Blink the LED aggressively to let you know it's trapped
            for(int i=0; i<10; i++) {
                HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                HAL_Delay(100);
            }
            
            currentPhase = DONE; // Break the loop so it returns to STATE_IDLE
            break; 
        }
    }
}