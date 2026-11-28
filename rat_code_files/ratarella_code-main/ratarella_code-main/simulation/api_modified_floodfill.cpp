#include <iostream>
#include <vector>
#include <queue>
#include <string> 
#include <algorithm>

using namespace std;

// ======================================================================
// --- MMS API WRAPPER ---
// Interfaces with the Micromouse Simulator (MMS)
// ======================================================================
class API {
public:
    static bool wallFront() { cout << "wallFront" << endl; string res; cin >> res; return res == "true"; }
    static bool wallRight() { cout << "wallRight" << endl; string res; cin >> res; return res == "true"; }
    static bool wallLeft() { cout << "wallLeft" << endl; string res; cin >> res; return res == "true"; }
    static void moveForward() { cout << "moveForward" << endl; string res; cin >> res; }
    static void turnRight() { cout << "turnRight" << endl; string res; cin >> res; }
    static void turnLeft() { cout << "turnLeft" << endl; string res; cin >> res; }
    static void setText(int x, int y, string text) { cout << "setText " << x << " " << y << " " << text << endl; }
    static void setWall(int x, int y, char direction) { cout << "setWall " << x << " " << y << " " << direction << endl; }
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
    static void log(string text) { cout << "log " << text << endl; }
};

// ======================================================================
// --- DATA STRUCTURES & GLOBALS ---
// ======================================================================
enum Phase { SEARCH_GOAL, SEARCH_START, FAST_RUN, DONE };
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct Cell {
    int dist;                   // Distance to current target
    bool physically_visited;    // True if the mouse has physically entered this cell
    bool walls[4];              // 0:North, 1:East, 2:South, 3:West
    
    Cell() : dist(255), physically_visited(false) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

const int N = 16;
Cell maze[N][N];

// Kinematic mapping: N(+y), E(+x), S(-y), W(-x)
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH; 

// ======================================================================
// --- HELPER FUNCTIONS ---
// ======================================================================

// Updates the simulator UI with current distance values
void drawDistances() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j].dist == 255) API::setText(i, j, "");
            else API::setText(i, j, to_string(maze[i][j].dist));
        }
    }
}

// Orients the physical robot to face a new target direction
void turnToFace(Orientation targetDir) {
    while (facing != targetDir) {
        if ((facing + 1) % 4 == targetDir) {
            API::turnRight();
            facing = static_cast<Orientation>((facing + 1) % 4);
        } else if ((facing + 2) % 4 == targetDir) {
            API::turnRight();
            API::turnRight();
            facing = targetDir; // 180 degree turn
        } else {
            API::turnLeft();
            facing = static_cast<Orientation>((facing + 3) % 4);
        }
    }
}

// ======================================================================
// --- CORE ALGORITHMS ---
// ======================================================================

// GLOBAL FLOODFILL: Used only when targets completely change (e.g., swapping phases).
// Wipes the whole map and recalculates all distances using a Breadth-First Search.
void globalFloodfill(const vector<pair<int, int>>& targets, Phase phase) {
    // 1. Reset all distances to "infinity" (255)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) maze[i][j].dist = 255;
    }

    queue<pair<int, int>> q;
    
    // 2. Set target cells to 0 and queue them
    for (auto& t : targets) {
        maze[t.first][t.second].dist = 0;
        q.push(t);
    }

    // 3. Ripple out distances
    while (!q.empty()) {
        auto curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            if (!maze[curr.first][curr.second].walls[i]) {
                int nx = curr.first + dx[i];
                int ny = curr.second + dy[i];

                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    // FAST_RUN SAFETY: Pretend unvisited cells are walls so we don't route through unknown territory
                    if (phase == FAST_RUN && !maze[nx][ny].physically_visited) continue;

                    // If cell is unvisited by the floodfill, assign distance and queue it
                    if (maze[nx][ny].dist == 255) {
                        maze[nx][ny].dist = maze[curr.first][curr.second].dist + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
    drawDistances();
}

// LOCAL UPDATE (MODIFIED FLOODFILL): The secret sauce for speed.
// Only recalculates cells whose distances are broken by a newly discovered wall.
void localUpdate(queue<pair<int, int>>& q, const vector<pair<int, int>>& targets, Phase phase) {
    while (!q.empty()) {
        auto curr = q.front();
        q.pop();
        int cx = curr.first;
        int cy = curr.second;

        // Skip target cells; their distance is locked at 0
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
                
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (phase == FAST_RUN && !maze[nx][ny].physically_visited) continue;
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
                    if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
    drawDistances();
}

// Translates relative sensor data to absolute map walls and queues affected cells
void markWall(int x, int y, int d, queue<pair<int, int>>& updateQueue) {
    if (!maze[x][y].walls[d]) { // Only process if it's a completely new wall
        maze[x][y].walls[d] = true;
        API::setWall(x, y, "nesw"[d]); // Update MMS visualizer
        updateQueue.push({x, y});      // Queue current cell for distance check

        // Walls have two sides. Update the neighbor's shared wall too!
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(d + 2) % 4] = true;
            updateQueue.push({nx, ny}); // Queue neighbor for distance check
        }
    }
}

// ======================================================================
// --- MAIN LOOP ---
// ======================================================================
int main() {
    API::log("Starting Intelligent Modified Floodfill...");
    
    pair<int,int> currentPos = {0,0};
    maze[0][0].physically_visited = true;
    API::setColor(0, 0, 'G');

    // Standard Micromouse Targets
    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    
    Phase currentPhase = SEARCH_GOAL;

    // Initial map calculation assuming an empty maze
    globalFloodfill(centerGoals, currentPhase);

    while (currentPhase != DONE) {
        queue<pair<int, int>> updateQueue;

        // --- 1. SENSING PHASE ---
        // We only map new walls if we are exploring. During FAST_RUN, we trust the map.
        if (currentPhase != FAST_RUN) {
            int absFront = facing;
            int absRight = (facing + 1) % 4;
            int absLeft  = (facing + 3) % 4;

            if (API::wallFront()) markWall(currentPos.first, currentPos.second, absFront, updateQueue);
            if (API::wallRight()) markWall(currentPos.first, currentPos.second, absRight, updateQueue);
            if (API::wallLeft())  markWall(currentPos.first, currentPos.second, absLeft, updateQueue);
            
            // If new walls were found, trigger the localized rapid update
            if (!updateQueue.empty()) {
                vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
                localUpdate(updateQueue, currentTargets, currentPhase);
            }
        }

        // --- 2. PHASE TRANSITIONS ---
        // If we reached our current target (distance is 0)
        if (maze[currentPos.first][currentPos.second].dist == 0) {
            if (currentPhase == SEARCH_GOAL) {
                API::log("Center reached! Calculating route back to Start.");
                currentPhase = SEARCH_START;
                globalFloodfill(startGoal, currentPhase);
                continue; // Skip movement this tick
            } 
            else if (currentPhase == SEARCH_START) {
                API::log("Returned to Start! Beginning HIGH SPEED RUN.");
                currentPhase = FAST_RUN;
                globalFloodfill(centerGoals, currentPhase); // Recalculate avoiding unknown squares
                continue; // Skip movement this tick
            } 
            else if (currentPhase == FAST_RUN) {
                API::log("SPEED RUN COMPLETE!");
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
            if (!maze[currentPos.first][currentPos.second].walls[i]) {
                int nx = currentPos.first + dx[i];
                int ny = currentPos.second + dy[i];
                
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    // FAST_RUN SAFETY
                    if (currentPhase == FAST_RUN && !maze[nx][ny].physically_visited) continue;

                    int cellDist = maze[nx][ny].dist;
                    
                    // TIE-BREAKER LOGIC (Pseudo-Weighted routing):
                    // Prefer going strictly downhill in distance.
                    // If multiple cells have the same distance, pick the one that doesn't require a turn.
                    if (cellDist < maze[currentPos.first][currentPos.second].dist) {
                        int turnCost = (i == facing) ? 0 : 1; 
                        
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
            currentPos.first += dx[bestDir];
            currentPos.second += dy[bestDir];
            
            // Mark cell as physically visited and update visualizer
            maze[currentPos.first][currentPos.second].physically_visited = true;
            API::setColor(currentPos.first, currentPos.second, 'G');
        } else {
            // Failsafe: Dead end reached or trapped. Turn around.
            API::log("Trapped/Dead End. Turning around.");
            API::turnRight();
            API::turnRight();
            facing = static_cast<Orientation>((facing + 2) % 4);
        }
    }

    return 0;
}