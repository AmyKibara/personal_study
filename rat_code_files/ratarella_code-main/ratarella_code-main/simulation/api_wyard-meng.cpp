#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

/* WYARD AND MENG LOGIC 
 * Cells are assigned "Potential Values". 
 * Walls represent infinite potential (barriers).
 * The Goal represents zero potential (sink).
 * The robot follows the steepest downward gradient of potential.
*/

// --- SIMULATOR API ---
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
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
};

// --- DATA STRUCTURES ---
enum Phase { TO_GOAL, TO_START, FAST_RUN, DONE };
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

const int N = 16;
const int INF = 255;

struct Cell {
    int potential;//distance to goal
    bool visited;
    bool walls[4]; // N, E, S, W
    Cell() : potential(INF), visited(false) {
        for(int i=0; i<4; i++) walls[i] = false;
    }
};

// --- GLOBALS ---
Cell maze[N][N];
int dx[4] = {0, 1, 0, -1}; // offset arrays for N,E,S,W
int dy[4] = {1, 0, -1, 0};
Orientation facing = NORTH;
pair<int, int> pos = {0, 0};

// --- LOGIC FUNCTIONS ---

void updateVisuals() {
    //Loops through every cell in the maze and displays its current "Potential Value" as text in the simulator.
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            if (maze[x][y].potential == INF) API::setText(x, y, "inf");
            else API::setText(x, y, to_string(maze[x][y].potential));
        }
    }
}

void initPerimeter() {
    // Pre-fill the outer walls of the 16x16 maze to prevent unnecessary sensor checks and logic leaks
    for (int i = 0; i < N; i++) {
        maze[i][0].walls[SOUTH] = true;
        maze[i][N-1].walls[NORTH] = true;
        maze[0][i].walls[WEST] = true;
        maze[N-1][i].walls[EAST] = true;
        
        API::setWall(i, 0, 's');
        API::setWall(i, N-1, 'n');
        API::setWall(0, i, 'w');
        API::setWall(N-1, i, 'e');
    }
}

// Global Potential Update (Flood Fill style). Used when the goal targets change (switching phases) and resets enitre maze numbers to inf, sets targets to 0, and used BFS to mark neighbours as 1 and their neighbours as 2 etc
void recalculatePotentials(const vector<pair<int, int>>& targets, Phase currentPhase) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) maze[i][j].potential = INF;
    }

    queue<pair<int, int>> q;
    for (auto& t : targets) {
        maze[t.first][t.second].potential = 0;
        q.push(t);
    }
    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            if (!maze[curr.first][curr.second].walls[d]) {
                int nx = curr.first + dx[d];
                int ny = curr.second + dy[d];

                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    // In FAST_RUN, we treat unvisited cells as blocked (infinite potential)
                    if (currentPhase == FAST_RUN && !maze[nx][ny].visited) continue;

                    if (maze[nx][ny].potential == INF) {
                        maze[nx][ny].potential = maze[curr.first][curr.second].potential + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
    updateVisuals();
}

// Potential Update (Ripple effect). Triggered whenever a wall is detected by sensors and instead of resetting the whole maze it only updates cells affected by the new wall. 
void updatePotentialsSensorBased(queue<pair<int, int>>& q, const vector<pair<int, int>>& targets, Phase phase) {
    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();

        int x = curr.first;
        int y = curr.second;

        // Check if this is a target cell (target potential is always 0)
        bool isTarget = false;
        for (auto& t : targets) if (x == t.first && y == t.second) isTarget = true;
        if (isTarget) continue;
        // Wyard & Meng logic: Potential of cell = 1 + min(potentials of accessible neighbors)
        int minNeighborPotential = INF;
        for (int d = 0; d < 4; d++) {
            if (!maze[x][y].walls[d]) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (phase == FAST_RUN && !maze[nx][ny].visited) continue;
                    minNeighborPotential = min(minNeighborPotential, maze[nx][ny].potential);
                }
            }
        }
        int newPotential = (minNeighborPotential == INF) ? INF : minNeighborPotential + 1;
        if (maze[x][y].potential != newPotential) {
            maze[x][y].potential = newPotential;
            // Add neighbors to queue to ripple the change
            for (int d = 0; d < 4; d++) {
                if (!maze[x][y].walls[d]) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];
                    if (nx >= 0 && nx < N && ny >= 0 && ny < N) q.push({nx, ny});
                }
            }
        }
    }
}

void markWall(int x, int y, int dir, queue<pair<int, int>>& q) {
    //Sets the wall property in the maze array for the current cell, calls the api to draw the wall in the simulator, and marks the wall on the other side (if there's a wall North of (0,0), there is a wall South of (0,1))
    if (!maze[x][y].walls[dir]) {
        maze[x][y].walls[dir] = true;
        API::setWall(x, y, "nesw"[dir]);
        q.push({x, y});
        
        // Mark the other side of the wall
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(dir + 2) % 4] = true;
            q.push({nx, ny});
        }
    }
}

void turnTo(Orientation target) {
    //Compares current facing with the target. It uses math (facing + 1) % 4 to decide if it's faster to turn left or right until it faces the desired direction.
    if (facing == target) return;
    
    int diff = (target - facing + 4) % 4;
    
    if (diff == 1) {
        API::turnRight();
    } else if (diff == 3) {
        API::turnLeft();
    } else if (diff == 2) {
        // Optimized U-Turn
        API::turnRight();
        API::turnRight();
    }
    facing = target;

}

// --- MAIN CONTROL LOOP ---

int main() {
    API::log("Initializing Wyard & Meng Potential Logic...");
    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    Phase currentPhase = TO_GOAL;
    recalculatePotentials(centerGoals, currentPhase);
    while (currentPhase != DONE) {
        //Sets the current square to visited and colors it Green.
        maze[pos.first][pos.second].visited = true;
        API::setColor(pos.first, pos.second, 'B');
        //SENSOR INPUT (Update potentials based on new wall data)
        if (currentPhase != FAST_RUN) {
            //If not in FAST_RUN, it checks Front, Right, and Left for walls. If a wall is found, it calls markWall and triggers the "ripple" update to adjust the map's numbers.
            queue<pair<int, int>> rippleQueue;
            if (API::wallFront()) markWall(pos.first, pos.second, facing, rippleQueue);
            if (API::wallRight()) markWall(pos.first, pos.second, (facing + 1) % 4, rippleQueue);
            if (API::wallLeft())  markWall(pos.first, pos.second, (facing + 3) % 4, rippleQueue);
            if (!rippleQueue.empty()) {
                updatePotentialsSensorBased(rippleQueue, (currentPhase == TO_START ? startGoal : centerGoals), currentPhase);
                updateVisuals();
            }
        }

        // GOAL CHECKING; If potential is 0 and phase is TO_GOAL, switch to TO_START. If potential is 0 and phase is TO_START, switch to FAST_RUN (the robot now has a map and can go full speed).
        if (maze[pos.first][pos.second].potential == 0) {
            if (currentPhase == TO_GOAL) {
                API::log("Center Reached. Returning to Start...");
                currentPhase = TO_START;
                recalculatePotentials(startGoal, currentPhase);
                continue; 
            } else if (currentPhase == TO_START) {
                API::log("Start Reached. Commencing Fast Run...");
                currentPhase = FAST_RUN;
                recalculatePotentials(centerGoals, currentPhase);
                continue;
            } else {
                API::log("Mission Complete.");
                currentPhase = DONE;
                break;
            }
        }

        // MOVEMENT (Follow the steepest potential gradient)
        int bestDir = -1;
        int minPot = INF;
        //It ignores directions blocked by walls, looks for the neighbor with the lowest potential (the steepest drop) and if two directions have the same lowest number, it chooses the one it's already facing (to avoid unnecessary turning).
        for (int d = 0; d < 4; d++) {
            if (!maze[pos.first][pos.second].walls[d]) {
                int nx = pos.first + dx[d];
                int ny = pos.second + dy[d];

                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (currentPhase == FAST_RUN && !maze[nx][ny].visited) continue;

                    // Tie-breaker: If potentials are equal, prefer the direction we are already facing
                    if (maze[nx][ny].potential < minPot) {
                        minPot = maze[nx][ny].potential;
                        bestDir = d;
                    } else if (maze[nx][ny].potential == minPot && d == facing) {
                        bestDir = d;
                    }
                }
            }
        }

        if (bestDir != -1) {
            turnTo(static_cast<Orientation>(bestDir));
            API::moveForward();
            pos.first += dx[bestDir];
            pos.second += dy[bestDir];
        } else {
            // Dead end or trapped
            API::log("Error: Trapped! Recalculating...");
            turnTo(static_cast<Orientation>((facing + 2) % 4)); // Force a clean U-Turn
        }
    }

    return 0;
}