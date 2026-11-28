//back to home yea, with 248.1

#include <iostream>
#include <vector>
#include <queue>
#include <string> 
#include <algorithm>

//modified floodfill that only updates cells affected by a newly discovered wall, instead of recalculating the entire map; used after the first run when we have a mostly complete map and want to quickly update distances based on new information without having to redo the entire flood fill
using namespace std;

// --- SIMULATOR COMMS ---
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
    static void log(string text) { cout << "log " << text << endl; }
};

// --- DATA STRUCTURES ---
enum Phase { SEARCH_GOAL, SEARCH_START, FAST_RUN, DONE };
enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };

struct Cell {
    int dist;
    bool physically_visited;  
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
    
    Cell() : dist(255), physically_visited(false) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

// --- GLOBAL VARIABLES ---
const int N = 16;
Cell maze[N][N];

// Mapping matches MMS coordinates: +x is East, +y is North
int dx[4] = {0, 1, 0, -1}; // N, E, S, W
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH; 

// --- FUNCTIONS ---

// Update visual text for the entire maze
void drawDistances() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j].dist == 255) API::setText(i, j, "");
            else API::setText(i, j, to_string(maze[i][j].dist));
        }
    }
}

// Global Floodfill: Used ONLY when switching phases to completely reset the map targets
void globalFloodfill(const vector<pair<int, int>>& targets, Phase phase) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) maze[i][j].dist = 255;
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

                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    // FAST_RUN safety: ignore unvisited cells
                    if (phase == FAST_RUN && !maze[nx][ny].physically_visited) continue;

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

// Modified Floodfill Update: Only ripples through cells affected by a newly found wall
void localUpdate(queue<pair<int, int>>& q, const vector<pair<int, int>>& targets, Phase phase) {
    while (!q.empty()) {
        auto curr = q.front();
        q.pop();
        int cx = curr.first;
        int cy = curr.second;

        // The goal cells are permanently at distance 0
        bool isTarget = false;
        for (auto& t : targets) {
            if (cx == t.first && cy == t.second) { isTarget = true; break; }
        }
        if (isTarget) continue;

        // Find the lowest distance among accessible neighbors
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

        int newDist = (minDist == 255) ? 255 : minDist + 1;

        // If my distance violates the rule (dist != min_neighbor + 1), update and alert neighbors!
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

// Marks wall internally and adds affected cells to the update queue
void markWall(int x, int y, int d, queue<pair<int, int>>& updateQueue) {
    if (!maze[x][y].walls[d]) { // Only if it's a new wall
        maze[x][y].walls[d] = true;
        API::setWall(x, y, "nesw"[d]);
        updateQueue.push({x, y});

        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(d + 2) % 4] = true;
            updateQueue.push({nx, ny}); // The neighbor is also affected
        }
    }
}

void turnToFace(Orientation targetDir) {
    while(facing != targetDir) {
        if((facing + 1) % 4 == targetDir) {
            API::turnRight();
            facing = static_cast<Orientation>((facing + 1) % 4);
        } else if ((facing + 2) % 4 == targetDir) {
            API::turnRight();
            API::turnRight();
            facing = targetDir;
        } else {
            API::turnLeft();
            facing = static_cast<Orientation>((facing + 3) % 4);
        }
    }
}

// --- MAIN LOOP ---
int main() {
    API::log("Starting Modified Floodfill...");
    
    pair<int,int> currentPos = {0,0};
    maze[0][0].physically_visited = true;

    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    Phase currentPhase = SEARCH_GOAL;

    // Initial calculation
    globalFloodfill(centerGoals, currentPhase);

    while (currentPhase != DONE) {
        queue<pair<int, int>> updateQueue;

        // --- 1. SENSE ---
        if (currentPhase != FAST_RUN) {
            int absFront = facing;
            int absRight = (facing + 1) % 4;
            int absLeft  = (facing + 3) % 4;

            if (API::wallFront()) markWall(currentPos.first, currentPos.second, absFront, updateQueue);
            if (API::wallRight()) markWall(currentPos.first, currentPos.second, absRight, updateQueue);
            if (API::wallLeft())  markWall(currentPos.first, currentPos.second, absLeft, updateQueue);
            
            // If new walls were found, this triggers the localized rapid update
            if (!updateQueue.empty()) {
                vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
                localUpdate(updateQueue, currentTargets, currentPhase);
            }
        }

        // --- 2. CHECK GOAL STATE ---
        if (maze[currentPos.first][currentPos.second].dist == 0) {
            if (currentPhase == SEARCH_GOAL) {
                API::log("Goal reached! Mapping path back to Start.");
                currentPhase = SEARCH_START;
                globalFloodfill(startGoal, currentPhase);
                continue;
            } else if (currentPhase == SEARCH_START) {
                API::log("Returned to Start! Beginning FAST RUN.");
                currentPhase = FAST_RUN;
                globalFloodfill(centerGoals, currentPhase); // Recalculate avoiding unknown squares
                continue;
            } else if (currentPhase == FAST_RUN) {
                API::log("SPEED RUN COMPLETE! Finished.");
                currentPhase = DONE;
                break;
            }
        }

        // --- 3. ACT & MOVE ---
        int bestDir = -1;
        int minDist = 255;
        int leastTurnsCost = 1000;

        for (int i = 0; i < 4; i++) {
            if (!maze[currentPos.first][currentPos.second].walls[i]) {
                int nx = currentPos.first + dx[i];
                int ny = currentPos.second + dy[i];
                
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (currentPhase == FAST_RUN && !maze[nx][ny].physically_visited) continue;

                    int cellDist = maze[nx][ny].dist;
                    
                    // The Tie-Breaker: Prefer shorter distance, OR same distance but perfectly straight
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

        if (bestDir != -1) {
            turnToFace(static_cast<Orientation>(bestDir));
            API::moveForward();
            
            currentPos.first += dx[bestDir];
            currentPos.second += dy[bestDir];
            maze[currentPos.first][currentPos.second].physically_visited = true;
        } else {
            API::log("Stuck! Forcing 180 Turn.");
            API::turnRight();
            API::turnRight();
            facing = static_cast<Orientation>((facing + 2) % 4);
        }
    }

    return 0;
}
//5:383.2