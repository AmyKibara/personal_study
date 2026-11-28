/*
 * pca.cpp
 * 
 * PARTITION CENTRAL ALGORITHM (Exploration Phase)
 * A modified floodfill that uses quadrant biases. It prefers paths that point 
 * geometrically towards the center to prevent looping in corners.
 */

#include "GlobalMaze.h"
#include "controller.h"
#include "irs.h"
#include "main.h"
#include "motors.h"
#include <vector>
#include <queue>

using namespace std;

enum Phase { SEARCH_GOAL, SEARCH_START, DONE };

static bool isPCAPreferred(int x, int y, int direction) {
    if (x <= 7 && y <= 7) return (direction == 0 || direction == 1);
    if (x >= 8 && y <= 7) return (direction == 0 || direction == 3);
    if (x <= 7 && y >= 8) return (direction == 2 || direction == 1);
    if (x >= 8 && y >= 8) return (direction == 2 || direction == 3);
    return false;
}

static void updateDistances(const vector<pair<int, int>>& targets) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) maze[i][j].dist = 255;
    }
    
    queue<pair<int, int>> q;
    for (auto& t : targets) { 
        maze[t.first][t.second].dist = 0; 
        q.push(t); 
    }
    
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

static bool markWalls() {
    bool changed = false;
    int f = robotFacing;
    int r = (robotFacing + 1) % 4;
    int l = (robotFacing + 3) % 4;
    
    auto addWall = [&](int x, int y, int d) {
        if (!maze[x][y].walls[d]){
            maze[x][y].walls[d] = true;
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                maze[nx][ny].walls[(d + 2) % 4] = true;
            }
            changed = true;
        }       
    };
    
    // Hardware IR Reads
    if ((readIR(IR_FRONT_LEFT) > WALL_THRESHOLD) || (readIR(IR_FRONT_RIGHT) > WALL_THRESHOLD)) addWall(robotX, robotY, f);
    if (readIR(IR_RIGHT) > WALL_THRESHOLD) addWall(robotX, robotY, r);
    if (readIR(IR_LEFT) > WALL_THRESHOLD)  addWall(robotX, robotY, l);
    
    return changed;
}

void runPCA(bool returnHome) {
    vector<pair<int, int>> center = {{7,7}, {7,8}, {8,7}, {8,8}};
    vector<pair<int, int>> start = {{0,0}};
    
    Phase currentPhase = SEARCH_GOAL;
    bool mapUpdated = true; 

    while (currentPhase != DONE) {
        maze[robotX][robotY].physically_visited = true;
        
        if (markWalls()) mapUpdated = true;
        
        vector<pair<int, int>> targets = (currentPhase == SEARCH_START) ? start : center;
        if (mapUpdated){
            updateDistances(targets);
            mapUpdated = false;
        }
        
        if (maze[robotX][robotY].dist == 0) {
            if (currentPhase == SEARCH_GOAL) { 
                if (returnHome) {
                    currentPhase = SEARCH_START; 
                    mapUpdated = true; 
                    continue; 
                } else {
                    currentPhase = DONE;
                    break;
                }
            }
            else if (currentPhase == SEARCH_START) { 
                currentPhase = DONE; 
                break; 
            }
        }

        int bestDir = -1;
        int minDist = 255;
        bool preferredMatch = false;
        bool straightMatch = false;
        
        for (int i = 0; i < 4; i++) {
            if (!maze[robotX][robotY].walls[i]) {
                int nx = robotX + dx[i];
                int ny = robotY + dy[i];
                
                if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                    int d = maze[nx][ny].dist;
                    bool pcaIdeal = isPCAPreferred(robotX, robotY, i);
                    bool isStraight = (i == robotFacing);
                    
                    if (d < minDist) {
                        minDist = d;
                        bestDir = i;
                        straightMatch = isStraight;
                        preferredMatch = pcaIdeal;
                    } 
                    else if (d == minDist) {
                        if (isStraight && !straightMatch) {
                            bestDir = i;
                            straightMatch = true;
                            preferredMatch = pcaIdeal;
                        } 
                        else if (isStraight == straightMatch) {
                            if (pcaIdeal && !preferredMatch) {
                                bestDir = i;
                                preferredMatch = true;
                            }
                        }
                    }
                }
            }
        }
        
        // --- EXECUTE HARDWARE MOVEMENT ---
        if (bestDir != -1 && minDist != 255) {
            int turnDiff = (bestDir - robotFacing + 4) % 4;

            // STRICTLY Point Turns for Exploration to guarantee IR alignment
            if (turnDiff == 0) {
                move(1); // Straight
            } 
            else if (turnDiff == 1) {
                turn(1); // 90 deg right
                move(1);
            } 
            else if (turnDiff == 3) {
                turn(-1); // 90 deg left (using negative for left turn)
                move(1);
            } 
            else if (turnDiff == 2) {
                turn(2); // 180 deg U-turn
                move(1);
            }

            // Update internal coordinates
            robotFacing = static_cast<Orientation>(bestDir);
            robotX += dx[bestDir]; 
            robotY += dy[bestDir];

        } else {
            // --- THE "STUCK" FAILSAFE ---
            // If we reach here, minDist is 255. The mouse thinks there is NO path to the target.
            
            // Blink the LED aggressively to let you know it's trapped
            for(int i = 0; i < 10; i++) {
                HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                HAL_Delay(100);
            }
            
            currentPhase = DONE; // Break the loop so it returns to STATE_IDLE safely
            break; 
        }
    }
}