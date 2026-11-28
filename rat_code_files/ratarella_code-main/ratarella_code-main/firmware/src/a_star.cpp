/*
 * a_star.cpp
 * 
 * A* ALGORITHM (Speed Run Algorithm)
 * Standard floodfill treats every move as a cost of 1. A* uses a heuristic to guide the search, 
 * adding a movement cost and a turn cost, forcing the robot to prefer long, straight 
 * straightaways for high-speed runs.
 */

#include "GlobalMaze.h"
#include "controller.h"
#include "irs.h"
#include "main.h"
#include <vector>
#include <queue>
#include <cmath> // Required for abs()

using namespace std;

enum Phase { SEARCH_GOAL, SEARCH_START, DONE };

// True A* State including G, H, and F costs
struct State {
    int8_t x, y;
    Orientation dir;
    int16_t g; // Exact cost from Start to Current
    int16_t h; // Estimated distance from Current to Goal
    int16_t f; // Total Cost (F = G + H)
    
    // Min-Heap priority: Pick lowest F. If F is tied, pick lowest H (closest to goal)
    bool operator<(const State& other) const {
        if (f == other.f) return h > other.h; 
        return f > other.f;
    }
};

struct ParentInfo {
    int8_t px, py;
    Orientation pdir;
};

static int16_t gMap[MAZE_SIZE][MAZE_SIZE][4];
static ParentInfo parentMap[MAZE_SIZE][MAZE_SIZE][4];

// Manhattan Distance Heuristic
static int16_t calculateH(int x, int y, const vector<pair<int, int>>& targets) {
    int16_t minH = 30000;
    for (auto& t : targets) {
        // Multiply by 10 to match the movement cost scale
        int16_t dist = (abs(x - t.first) + abs(y - t.second)) * 10;
        if (dist < minH) minH = dist;
    }
    return minH;
}

static bool markWalls() {
    bool changed = false;
    int f = robotFacing;
    int r = (robotFacing + 1) % 4;
    int l = (robotFacing + 3) % 4;
    
    auto addWall = [&](int x, int y, int d) {
        if (!maze[x][y].walls[d]) {
            maze[x][y].walls[d] = true;
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE) {
                maze[nx][ny].walls[(d + 2) % 4] = true;
            }
            changed = true;
        }       
    };
    
    if ((readIR(IR_FRONT_LEFT) > WALL_THRESHOLD) || (readIR(IR_FRONT_RIGHT) > WALL_THRESHOLD)) addWall(robotX, robotY, f);
    if (readIR(IR_RIGHT) > WALL_THRESHOLD) addWall(robotX, robotY, r);
    if (readIR(IR_LEFT) > WALL_THRESHOLD)  addWall(robotX, robotY, l);
    
    return changed;
}

static pair<pair<int, int>, Orientation> computeNextMove(const vector<pair<int, int>>& targets) {
    for(int i = 0; i < MAZE_SIZE; i++) {
        for(int j = 0; j < MAZE_SIZE; j++) {
            for(int d = 0; d < 4; d++) gMap[i][j][d] = 30000;
        }
    }

    priority_queue<State> pq;
    
    int16_t startH = calculateH(robotX, robotY, targets);
    gMap[robotX][robotY][robotFacing] = 0;
    pq.push({(int8_t)robotX, (int8_t)robotY, robotFacing, 0, startH, startH});

    State bestTarget = {-1, -1, NORTH, 30000, 0, 30000};

    while(!pq.empty()) {
        State u = pq.top(); 
        pq.pop();

        // Skip if a better actual cost (G) was already found for this cell/direction
        if (u.g > gMap[u.x][u.y][u.dir]) continue;

        bool isGoal = false;
        for(auto& t : targets) {
            if (u.x == t.first && u.y == t.second) { isGoal = true; break; }
        }
        if (isGoal) {
            bestTarget = u;
            break; 
        }

        for(int ndir = 0; ndir < 4; ndir++) {
            if(maze[u.x][u.y].walls[ndir]) continue;

            int nx = u.x + dx[ndir];
            int ny = u.y + dy[ndir];

            if(nx < 0 || ny < 0 || nx >= MAZE_SIZE || ny >= MAZE_SIZE) continue;
            
            // STRICTLY pathfind through physically known cells (Safe for Arc Turns)
            if(!maze[nx][ny].physically_visited) continue;

            int turnDiff = abs(ndir - u.dir);
            if (turnDiff == 3) turnDiff = 1; 

            int moveCost = 10;
            int turnCost = turnDiff * 10; 
            int newG = u.g + moveCost + turnCost;

            if(newG < gMap[nx][ny][ndir]) {
                gMap[nx][ny][ndir] = newG;
                int16_t newH = calculateH(nx, ny, targets);
                int16_t newF = newG + newH;
                
                parentMap[nx][ny][ndir] = {u.x, u.y, u.dir}; 
                pq.push({(int8_t)nx, (int8_t)ny, static_cast<Orientation>(ndir), (int16_t)newG, newH, newF});
            }
        }
    }

    if (bestTarget.f == 30000) return {{-1, -1}, NORTH}; 

    int cx = bestTarget.x;
    int cy = bestTarget.y;
    Orientation cdir = bestTarget.dir;

    pair<int, int> nextCell = {-1, -1};
    Orientation nextDir = NORTH;

    // Backtrack to find the immediate next move
    while(cx != robotX || cy != robotY) {
        nextCell = {cx, cy};
        nextDir = cdir;

        ParentInfo p = parentMap[cx][cy][cdir];
        cx = p.px;
        cy = p.py;
        cdir = p.pdir;
    }

    return {nextCell, nextDir};
}

void runAStar(bool returnHome) {
    vector<pair<int, int>> center = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> start = {{0, 0}};
    
    Phase currentPhase = SEARCH_GOAL;

    while (currentPhase != DONE) {
        maze[robotX][robotY].physically_visited = true;
        markWalls(); // Continues to map in case of accidental bumps, ensuring safety

        vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? start : center;
        bool atGoal = false;
        
        for(auto& t : currentTargets) {
            if (robotX == t.first && robotY == t.second) {
                atGoal = true; break;
            }
        }

        if (atGoal) {
            if (currentPhase == SEARCH_GOAL) {
                if (returnHome) {
                    currentPhase = SEARCH_START;
                    continue;
                } else {
                    currentPhase = DONE;
                    break;
                }
            } else if (currentPhase == SEARCH_START) {
                currentPhase = DONE;
                break;
            }
        }

        auto nextMove = computeNextMove(currentTargets);
        pair<int, int> nextCell = nextMove.first;
        Orientation desiredDir = nextMove.second;

        // --- EXECUTE HARDWARE MOVEMENT ---
        if (nextCell.first == -1) {
            // Failsafe: Path completely blocked
            for(int i = 0; i < 10; i++) {
                HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                HAL_Delay(100);
            }
            currentPhase = DONE; 
            break; 
        } else {
            int turnDiff = (desiredDir - robotFacing + 4) % 4;

            // Arc turns are safe here because A* only plotted paths through "physically_visited" squares!
            if (turnDiff == 0) move(1);
            else if (turnDiff == 1) arcTurnRight();
            else if (turnDiff == 3) arcTurnLeft();
            else if (turnDiff == 2) {
                turn(2);
                move(1);
            }
            
            robotFacing = desiredDir;
            robotX += dx[robotFacing]; 
            robotY += dy[robotFacing];
        }
    }
}