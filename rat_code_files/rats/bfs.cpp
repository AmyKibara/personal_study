#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>


//Trémaux's Algorithm for exploration and Breadth-First Search (BFS) for optimization.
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
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
    static void clearAllColor() { cout << "clearAllColor" << endl; }
    static void clearAllText() { cout << "clearAllText" << endl; }
    
    // FIXED: Using cerr prevents I/O desync with the simulator's command parser
    static void log(string text) { cerr << text << endl; }
};

// --- DATA STRUCTURES ---
enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };
enum Phase { SEARCHING, RETURNING, SPEED_RUN, DONE };

struct Cell {
    int x, y;
    bool visited;
    bool walls[4]; 
    int pathMarks[4]; 
    
    Cell(int x=0, int y=0) : x(x), y(y), visited(false) {
        for(int i=0; i<4; i++) {
            walls[i] = false;
            pathMarks[i] = 0; 
        }
    }
};

// --- GLOBAL VARIABLES ---
const int N = 16;
Cell maze[N][N];

int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH; 

// --- HELPER FUNCTIONS ---

void markWall(int x, int y, int d) {
    if (x >= 0 && x < N && y >= 0 && y < N) {
        maze[x][y].walls[d] = true;
        maze[x][y].pathMarks[d] = 2; // Walls are permanently blocked paths
        API::setWall(x, y, "nesw"[d]);
        
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(d + 2) % 4] = true;
            maze[nx][ny].pathMarks[(d + 2) % 4] = 2;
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

// BREADTH-FIRST SEARCH: Calculates shortest path using ONLY safe, explored cells
vector<int> getShortestPath(pair<int,int> start, vector<pair<int,int>> goals) {
    bool visBFS[N][N] = {false};
    pair<int,int> parent[N][N];
    int dirToReach[N][N]; 
    queue<pair<int,int>> q;

    q.push(start);
    visBFS[start.first][start.second] = true;

    pair<int,int> reachedGoal = {-1, -1};

    while(!q.empty()) {
        auto curr = q.front();
        q.pop();

        int x = curr.first;
        int y = curr.second;

        for(auto g : goals) {
            if(x == g.first && y == g.second) {
                reachedGoal = curr;
                break;
            }
        }
        if(reachedGoal.first != -1) break;

        for(int d=0; d<4; d++) {
            if(!maze[x][y].walls[d]) { 
                int nx = x + dx[d];
                int ny = y + dy[d];
                
                // FIXED: '&& maze[nx][ny].visited' ensures it NEVER routes through unexplored black areas
                if(nx >= 0 && nx < N && ny >= 0 && ny < N && !visBFS[nx][ny] && maze[nx][ny].visited) {
                    visBFS[nx][ny] = true;
                    parent[nx][ny] = curr;
                    dirToReach[nx][ny] = d;
                    q.push({nx, ny});
                }
            }
        }
    }

    vector<int> path;
    if(reachedGoal.first == -1) return path; // Failsafe
    
    pair<int,int> curr = reachedGoal;
    while(curr.first != start.first || curr.second != start.second) {
        path.push_back(dirToReach[curr.first][curr.second]);
        curr = parent[curr.first][curr.second];
    }
    
    reverse(path.begin(), path.end());
    return path;
}

// --- MAIN PROGRAM ---
int main() {
    API::log("Phase 1: True Tremaux Search Started.");
    
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            maze[i][j].x = i; maze[i][j].y = j;
        }
    }

    pair<int,int> currentPos = {0,0};
    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    
    int entryDir = -1; 
    Phase currentPhase = SEARCHING;
    vector<int> calculatedPath; 

    while (currentPhase != DONE) {
        int x = currentPos.first;
        int y = currentPos.second;

        // --- 1. SENSE WALLS ---
        int absFront = facing;
        int absRight = (facing + 1) % 4;
        int absLeft  = (facing + 3) % 4;

        if (API::wallFront()) markWall(x, y, absFront);
        if (API::wallRight()) markWall(x, y, absRight);
        if (API::wallLeft())  markWall(x, y, absLeft);

        // ==========================================
        // PHASE 1: TRÉMAUX SEARCHING
        // ==========================================
        if (currentPhase == SEARCHING) {
            
            bool atGoal = false;
            for(auto& t : centerGoals) {
                if (x == t.first && y == t.second) atGoal = true;
            }
            
            if (atGoal) {
                API::log("Goal found! Calculating safe return path...");
                maze[x][y].visited = true; // Ensure goal is marked visited for BFS
                API::clearAllColor();
                
                currentPhase = RETURNING;
                calculatedPath = getShortestPath(currentPos, startGoal);
                continue; 
            }

            int bestDir = -1;

            // Rule 1: Loop Detection
            if (maze[x][y].visited && entryDir != -1 && maze[x][y].pathMarks[entryDir] == 1) {
                bestDir = entryDir; // Force U-Turn
            } else {
                maze[x][y].visited = true;
                API::setColor(x, y, 'b'); // lowercase 'b' for blue
                
                int dirPriority[4] = { facing, (facing + 1) % 4, (facing + 3) % 4, (facing + 2) % 4 };

                // Rule 2: Unmarked paths (0)
                for (int i = 0; i < 4; i++) {
                    int d = dirPriority[i];
                    if (!maze[x][y].walls[d] && maze[x][y].pathMarks[d] == 0) {
                        bestDir = d; break;
                    }
                }

                // Rule 3: 1-mark paths (Backtracking)
                if (bestDir == -1) {
                    for (int i = 0; i < 4; i++) {
                        int d = dirPriority[i];
                        if (!maze[x][y].walls[d] && maze[x][y].pathMarks[d] == 1) {
                            bestDir = d; break;
                        }
                    }
                }
            }

            if (bestDir != -1) {
                maze[x][y].pathMarks[bestDir]++;
                int nx = x + dx[bestDir];
                int ny = y + dy[bestDir];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    maze[nx][ny].pathMarks[(bestDir + 2) % 4]++;
                }

                turnToFace(static_cast<Orientation>(bestDir));
                API::moveForward();
                currentPos = {nx, ny};
                entryDir = (bestDir + 2) % 4;
            } else {
                API::log("FATAL ERROR: Stuck.");
                break;
            }
        }

        // ==========================================
        // PHASE 2 & 3: BFS PATH EXECUTION
        // ==========================================
        else if (currentPhase == RETURNING || currentPhase == SPEED_RUN) {
            
            if (calculatedPath.empty()) {
                if (currentPhase == RETURNING) {
                    API::log("Returned to Start! Beginning SPEED RUN.");
                    API::clearAllColor();
                    
                    currentPhase = SPEED_RUN;
                    calculatedPath = getShortestPath({0,0}, centerGoals);
                    
                    // Paint optimal route yellow
                    pair<int,int> temp = {0,0};
                    for(int d : calculatedPath) {
                        API::setColor(temp.first, temp.second, 'y'); // lowercase 'y'
                        temp.first += dx[d]; temp.second += dy[d];
                    }
                    API::setColor(temp.first, temp.second, 'g'); // lowercase 'g'
                } 
                else if (currentPhase == SPEED_RUN) {
                    API::log("SPEED RUN COMPLETE! Maze Solved.");
                    currentPhase = DONE;
                }
                continue;
            }

            int nextMoveDir = calculatedPath.front();
            calculatedPath.erase(calculatedPath.begin()); 

            turnToFace(static_cast<Orientation>(nextMoveDir));
            API::moveForward();
            
            currentPos.first += dx[nextMoveDir];
            currentPos.second += dy[nextMoveDir];
        }
    }

    return 0;
}