#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <string> 
#include <algorithm>
#include <utility>
#include <cmath> // For abs()

//A* algorithm with turn penalties for the speed run; this is used in the third phase after we have a complete map and want to find the optimal path to the goal while minimizing turns as much as possible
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
    int x, y;
    bool physically_visited;  
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
    
    Cell(int x=0, int y=0) : x(x), y(y), physically_visited(false) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

// The State used in A*
struct State {
    int x, y;
    Orientation dir;
    int g; // Exact cost from Start to Current
    int h; // Estimated distance from Current to Goal
    int f; // Total Cost (F = G + H)
    
    // Min-Heap priority: Pick lowest F. If F is tied, pick lowest H (closest to goal!)
    bool operator<(const State& other) const {
        if (f == other.f) return h > other.h; 
        return f > other.f;
    }
};

struct ParentInfo {
    int px, py;
    Orientation pdir;
};

// --- GLOBAL VARIABLES ---
const int N = 16;
Cell maze[N][N];

// Mapping matches MMS coordinates: +x is East, +y is North
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH; 

// Stores the "G" cost (actual cost from start) to prevent redundant processing
int gMap[N][N][4];
ParentInfo parentMap[N][N][4];

// --- FUNCTIONS ---

// Visualizes walls
void markWall(int x, int y, int d) {
    if (x >= 0 && x < N && y >= 0 && y < N) {
        maze[x][y].walls[d] = true;
        API::setWall(x, y, "nesw"[d]);
        
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(d + 2) % 4] = true;
        }
    }
}

// Physical robot rotation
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

// The Heuristic: Calculates the "Manhattan Distance" to the closest target
int calculateH(int x, int y, const vector<pair<int, int>>& targets) {
    int minH = 100000;
    for (auto& t : targets) {
        // We multiply by 10 because our movement cost is 10. (Keeping G and H on the same scale)
        int dist = (abs(x - t.first) + abs(y - t.second)) * 10;
        minH = min(minH, dist);
    }
    return minH;
}

// --- A* ALGORITHM ---
pair<pair<int, int>, Orientation> computeNextMoveAStar(pair<int, int> startPos, Orientation startDir, const vector<pair<int, int>>& targets, Phase phase) {
    
    // 1. Reset map to Infinity
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            for(int d=0; d<4; d++) gMap[i][j][d] = 100000;
        }
    }

    priority_queue<State> pq;

    // 2. Setup the initial state
    int startH = calculateH(startPos.first, startPos.second, targets);
    gMap[startPos.first][startPos.second][startDir] = 0;
    pq.push({startPos.first, startPos.second, startDir, 0, startH, 0 + startH});

    State bestTarget = {-1, -1, NORTH, 100000, 0, 100000};

    // 3. The Search Loop
    while(!pq.empty()) {
        State u = pq.top(); 
        pq.pop();

        // Skip if we already found a cheaper G-cost to this exact state
        if (u.g > gMap[u.x][u.y][u.dir]) continue;

        // Have we reached a goal? 
        bool isGoal = false;
        for(auto& t : targets) {
            if (u.x == t.first && u.y == t.second) { isGoal = true; break; }
        }
        if (isGoal) {
            bestTarget = u;
            break; // A* guarantees this is the cheapest path when it hits the target!
        }

        // Try expanding to neighbors
        for(int ndir=0; ndir<4; ndir++) {
            if(maze[u.x][u.y].walls[ndir]) continue;

            int nx = u.x + dx[ndir];
            int ny = u.y + dy[ndir];

            if(nx < 0 || ny < 0 || nx >= N || ny >= N) continue;
            
            // Fast Run Safety
            if(phase == FAST_RUN && !maze[nx][ny].physically_visited) continue;

            // Apply turn penalty exactly like Weighted Dijkstra
            int turnDiff = abs(ndir - u.dir);
            if (turnDiff == 3) turnDiff = 1; 

            int moveCost = 10;
            int turnCost = turnDiff * 10; 
            
            int newG = u.g + moveCost + turnCost;

            if(newG < gMap[nx][ny][ndir]) {
                gMap[nx][ny][ndir] = newG;
                
                // Calculate new H and F
                int newH = calculateH(nx, ny, targets);
                int newF = newG + newH;

                parentMap[nx][ny][ndir] = {u.x, u.y, u.dir}; 
                pq.push({nx, ny, static_cast<Orientation>(ndir), newG, newH, newF});
            }
        }
    }

    // 4. Visual Cleanup: Draw G-Costs on the maze (Only for cells A* actually bothered to search!)
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            int minG = 100000;
            for(int d=0; d<4; d++) minG = min(minG, gMap[i][j][d]);
            
            if (minG != 100000) API::setText(i, j, to_string(minG));
            else API::setText(i, j, ""); // Leaves unsearched cells blank!
        }
    }

    if (bestTarget.f == 100000) return {{-1, -1}, NORTH}; 

    // 5. Backtrack from the Goal to the Start to find our Immediate Next Step
    int cx = bestTarget.x;
    int cy = bestTarget.y;
    Orientation cdir = bestTarget.dir;

    pair<int, int> nextCell = {-1, -1};
    Orientation nextDir = NORTH;

    while(cx != startPos.first || cy != startPos.second) {
        nextCell = {cx, cy};
        nextDir = cdir;

        ParentInfo p = parentMap[cx][cy][cdir];
        cx = p.px;
        cy = p.py;
        cdir = p.pdir;
    }

    return {nextCell, nextDir};
}

// --- MAIN LOOP ---
int main() {
    API::log("Starting A* (A-Star) sequence...");
    
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            maze[i][j].x = i; maze[i][j].y = j;
        }
    }

    pair<int,int> currentPos = {0,0};
    maze[0][0].physically_visited = true;

    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    Phase currentPhase = SEARCH_GOAL;

    while (currentPhase != DONE) {
        
        // --- 1. SENSE ---
        if (currentPhase != FAST_RUN) {
            int absFront = facing;
            int absRight = (facing + 1) % 4;
            int absLeft  = (facing + 3) % 4;

            if (API::wallFront()) markWall(currentPos.first, currentPos.second, absFront);
            if (API::wallRight()) markWall(currentPos.first, currentPos.second, absRight);
            if (API::wallLeft())  markWall(currentPos.first, currentPos.second, absLeft);
        }

        // --- 2. CHECK PHASE ---
        vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
        bool atGoal = false;
        for(auto& t : currentTargets) {
            if (currentPos.first == t.first && currentPos.second == t.second) {
                atGoal = true; break;
            }
        }

        if (atGoal) {
            if (currentPhase == SEARCH_GOAL) {
                API::log("Goal reached! Mapping path back to Start.");
                currentPhase = SEARCH_START;
                continue;
            } else if (currentPhase == SEARCH_START) {
                API::log("Returned to Start! Beginning FAST RUN.");
                currentPhase = FAST_RUN;
                continue;
            } else if (currentPhase == FAST_RUN) {
                API::log("SPEED RUN COMPLETE! Finished.");
                currentPhase = DONE;
                break;
            }
        }

        // --- 3. COMPUTE A* MAP & GET NEXT MOVE ---
        auto nextMove = computeNextMoveAStar(currentPos, facing, currentTargets, currentPhase);
        pair<int, int> nextCell = nextMove.first;
        Orientation desiredDir = nextMove.second;

        // --- 4. ACT ---
        if (nextCell.first == -1) {
            API::log("Stuck! Forcing 180 Turn.");
            API::turnRight();
            API::turnRight();
            facing = static_cast<Orientation>((facing + 2) % 4);
        } else {
            turnToFace(desiredDir);
            API::moveForward();
            
            currentPos = nextCell;
            maze[currentPos.first][currentPos.second].physically_visited = true;
        }
    }

    return 0;
}