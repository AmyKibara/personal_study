//WEIGHTED DIJKSTRA; Standard dijkstra treats every move as a cost of 1, while weighted penalizes turns, adding a movement cost and a turn cost, willing robot to prefer straight path over zigzag path
#include <iostream>
#include <vector>
#include <queue>//for priority queu
#include <limits>
#include <string> 
#include <algorithm>
#include <utility>
#include <cmath> //for tuen differences
using namespace std;
//weighted 248.1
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
    //stores the map in memory
    int x, y;
    bool visited;// Crucial for Fast Run to avoid unknown territory
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
    Cell(int x=0, int y=0) : x(x), y(y), visited(false) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

// Represents a cell for Weighted Dijkstra; different from Cell struct as it needs to track direction and cost for the priority queue, first cell just represents the robot's current state, and the rest are used for pathfinding
struct State {
    int x, y;
    Orientation dir;//direction robot faces in tht cell
    int cost;
    bool operator<(const State& other) const {
        return cost > other.cost;//priority queue normally puts largest first, so we invert the comparison to get lowest cost first
    }
};

// Stores the previous cell/direction to backtrack and find the path after Dijkstra finishes.  
struct ParentInfo {
    int px, py;
    Orientation pdir;
};

// --- GLOBAL VARIABLES ---
const int N = 16;
Cell maze[N][N];

// Mapping matches MMS coordinates: +x is East, +y is North
int dx[4] = {0, 1, 0, -1}; // N, E, S, W
int dy[4] = {1, 0, -1, 0}; 
Orientation facing = NORTH; 

// 3D Arrays for State-based Dijkstra: [X][Y][Direction]
int distMap[N][N][4];
ParentInfo parentMap[N][N][4];

// --- FUNCTIONS ---

// Update walls visually in the simulator and internally in memory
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

// Helper to turn absolute directions physically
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

// WEIGHTED DIJKSTRA ALGORITHM
// Calculates the shortest path FROM the robot TO the target penalizing turns
pair<pair<int, int>, Orientation> computeNextMove(pair<int, int> startPos, Orientation startDir, const vector<pair<int, int>>& targets, Phase phase) {
    
    // 1. Reset the distance map to Infinity (100,000)
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            for(int d=0; d<4; d++) distMap[i][j][d] = 100000;
        }
    }

    priority_queue<State> pq;

    // 2. Push Robot's exact current state to Queue
    distMap[startPos.first][startPos.second][startDir] = 0;
    pq.push({startPos.first, startPos.second, startDir, 0});

    State bestTarget = {-1, -1, NORTH, 100000};

    // 3. Compute Map
    while(!pq.empty()) {
        State u = pq.top(); 
        pq.pop();

        // Skip if we already found a cheaper way to reach this exact state
        if (u.cost > distMap[u.x][u.y][u.dir]) continue;

        // Check if we hit ANY goal cell
        bool isGoal = false;
        for(auto& t : targets) {
            if (u.x == t.first && u.y == t.second) { isGoal = true; break; }
        }
        if (isGoal) {
            bestTarget = u;
            break; // Dijkstra guarantees this is the absolute cheapest path
        }

        // Try moving in all 4 directions
        for(int ndir=0; ndir<4; ndir++) {
            if(maze[u.x][u.y].walls[ndir]) continue;

            int nx = u.x + dx[ndir];
            int ny = u.y + dy[ndir];

            if(nx < 0 || ny < 0 || nx >= N || ny >= N) continue;
            
            // In FAST RUN, don't risk paths we haven't mapped physically yet
            if(phase == FAST_RUN && !maze[nx][ny].visited) continue;

            // --- WEIGHT PENALTY MATH ---
            int turnDiff = abs(ndir - u.dir);
            if (turnDiff == 3) turnDiff = 1; // 270 degrees is just a 90 degree turn

            int moveCost = 10;
            int turnCost = turnDiff * 10; // Penalize 10 points per 90-degree turn
            
            int newCost = u.cost + moveCost + turnCost;

            if(newCost < distMap[nx][ny][ndir]) {
                distMap[nx][ny][ndir] = newCost;
                parentMap[nx][ny][ndir] = {u.x, u.y, u.dir}; // Remember how we got here
                pq.push({nx, ny, static_cast<Orientation>(ndir), newCost});
            }
        }
    }

    // 4. Update the visual text on the maze to show "Cost from Robot"
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            int minCost = 100000;
            for(int d=0; d<4; d++) minCost = min(minCost, distMap[i][j][d]); // Find cheapest arrival direction
            
            if (minCost != 100000) API::setText(i, j, to_string(minCost));
            else API::setText(i, j, "");
        }
    }

    // If completely trapped
    if (bestTarget.cost == 100000) return {{-1, -1}, NORTH}; 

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
    API::log("Starting Dijkstra Weighted sequence...");
    
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            maze[i][j].x = i; maze[i][j].y = j;
        }
    }

    pair<int,int> currentPos = {0,0};
    maze[0][0].visited = true;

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

        // --- 3. COMPUTE MAP & GET NEXT MOVE ---
        auto nextMove = computeNextMove(currentPos, facing, currentTargets, currentPhase);
        pair<int, int> nextCell = nextMove.first;
        Orientation desiredDir = nextMove.second;

        // --- 4. ACT ---
        if (nextCell.first == -1) {
            // Failsafe if completely boxed in / graph breaks
            API::log("Stuck! Forcing 180 Turn.");
            API::turnRight();
            API::turnRight();
            facing = static_cast<Orientation>((facing + 2) % 4);
        } else {
            turnToFace(desiredDir);
            API::moveForward();
            
            currentPos = nextCell;
            maze[currentPos.first][currentPos.second].visited = true;
        }
    }

    return 0;
}