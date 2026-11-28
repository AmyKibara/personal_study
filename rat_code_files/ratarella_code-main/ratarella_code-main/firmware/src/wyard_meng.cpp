/*
 * wyard_meng.cpp
 * 
 * FINAL SPEED RUN EXECUTION
 * The maze is already mapped. This algorithm calculates the steepest potential 
 * gradient from start to finish in memory, compresses the path into high-speed 
 * continuous movements, and executes them.
 */

#include "GlobalMaze.h"
#include "controller.h"
#include "main.h" // For LED failsafe
#include <vector>
#include <queue>

using namespace std;

static int potentialMap[MAZE_SIZE][MAZE_SIZE];
const int INF = 255;

// 1. Generate the gradient map from the target down to the start
static void generatePotentialField(const vector<pair<int, int>>& targets) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) potentialMap[i][j] = INF;
    }

    queue<pair<int, int>> q;
    for (auto& t : targets) {
        potentialMap[t.first][t.second] = 0;
        q.push(t);
    }

    while (!q.empty()) {
        auto curr = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            if (!maze[curr.first][curr.second].walls[d]) {
                int nx = curr.first + dx[d];
                int ny = curr.second + dy[d];

                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    
                    // CRITICAL FOR SPEED RUN: Only plot paths through cells the robot has physically seen!
                    if (!maze[nx][ny].physically_visited) continue;

                    if (potentialMap[nx][ny] == INF) {
                        potentialMap[nx][ny] = potentialMap[curr.first][curr.second] + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
}

void runWyardMeng() {
    // 1. Calculate the field
    vector<pair<int, int>> targets = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    generatePotentialField(targets);

    // 2. Pre-calculate the ENTIRE path in memory before moving a single motor
    vector<int> plannedMoves; 
    int simX = robotX;
    int simY = robotY;
    int simFacing = robotFacing;

    while (potentialMap[simX][simY] != 0) {
        int bestDir = -1;
        int minPot = INF;

        for (int d = 0; d < 4; d++) {
            if (!maze[simX][simY].walls[d]) {
                int nx = simX + dx[d];
                int ny = simY + dy[d];
                
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    if (potentialMap[nx][ny] < minPot) {
                        minPot = potentialMap[nx][ny];
                        bestDir = d;
                    } else if (potentialMap[nx][ny] == minPot && d == simFacing) {
                        // Wyard Meng Tie-breaker: Always prefer straight lines for speed
                        bestDir = d;
                    }
                }
            }
        }

        // Failsafe: No safe path known to the center. Abort the speedrun.
        if (bestDir == -1) {
            for(int i = 0; i < 10; i++) {
                HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                HAL_Delay(100);
            }
            return; 
        }

        plannedMoves.push_back(bestDir);
        simX += dx[bestDir];
        simY += dy[bestDir];
        simFacing = bestDir;
    }

    // 3. EXECUTE COMPRESSED PATH (The Speed Run)
    bool isFirstMove = true;

    for (size_t i = 0; i < plannedMoves.size(); i++) {
        int targetDir = plannedMoves[i];
        
        // Path Compression: Count consecutive straight cells
        int straightCount = 1;
        while ((i + 1) < plannedMoves.size() && plannedMoves[i + 1] == targetDir) {
            straightCount++;
            i++; // Bundle it
        }

        // Handle the turn and adjust the straight count
        if (targetDir != robotFacing) {
            int turnDiff = (targetDir - robotFacing + 4) % 4;
            
            // If the robot is at a dead stop at the very start line, do a safe point-turn
            // Otherwise, carve a high-speed Arc Turn.
            if (isFirstMove || turnDiff == 2) {
                if (turnDiff == 1) turn(1);
                else if (turnDiff == 3) turn(-1);
                else if (turnDiff == 2) turn(2);
                
                // Point turns don't consume forward blocks, so straightCount stays the same.
            } 
            else {
                if (turnDiff == 1) {
                    arcTurnRight();
                    straightCount--; // Arc turn consumes the first forward block!
                } else if (turnDiff == 3) {
                    arcTurnLeft();
                    straightCount--; // Arc turn consumes the first forward block!
                }
                
                // Update internal coordinates for the cell the arc turn ate
                robotX += dx[targetDir];
                robotY += dy[targetDir];
            }
            
            robotFacing = static_cast<Orientation>(targetDir);
        }

        // Fire the remainder of the straightaway in ONE smooth PID command!
        if (straightCount > 0) {
            move(straightCount); 
            robotX += dx[robotFacing] * straightCount;
            robotY += dy[robotFacing] * straightCount;
        }

        isFirstMove = false;
    }
}