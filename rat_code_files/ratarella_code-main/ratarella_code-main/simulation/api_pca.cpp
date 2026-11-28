#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
using namespace std;


/* PARTITION CENTRAL ALGORITHM 
This is a modified flood fill that assigns directional preferences to each cell based on which quadrant of the maze it's in, with the goal of guiding the robot towards the center and preventing it from getting stuck in loops in the corners; this is used in the first phase when we have no information about the maze and want to quickly find the goal while also mapping out a path back to start 
*/


// --- SIMULATOR COMMS (MMS) ---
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

// --- GLOBAL VARIABLES ---
//phase keeps track of the current run, orientation maps directions to numbers
enum Phase { SEARCH_GOAL, SEARCH_START, FAST_RUN, DONE };
enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };
//The cell object represents a sinlge 1x1 square in the maze, dist is how many steps the cell is from the target, visited tracks if the robot, walls[4] is an array that tracks if there's a wall to the N,E,S,W, and Cell() is the constructor that initializes the distance to of each cell to 255, marks it unvisited and assumes theres no walls until proven otherwise
struct Cell {
    int dist;
    bool visited;
    bool walls[4]; // N, E, S, W
    Cell() : dist(255), visited(false) { for(int i=0; i<4; i++) walls[i] = false; }
};
//2d array of cell objects called maze--inernal memory of the maze map
const int N = 16;
Cell maze[N][N];
//changes in corresponding directions
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 
//initial orientation == 0 and position (bottom left)
Orientation facing = NORTH;
pair<int,int> pos = {0,0};

// --- PARTITION CENTRAL LOGIC ---
// Function declaration for the PCA tie-breaker algorithm. It takes the robot's current coordinates and a proposed direction, and returns true if that direction points toward the center of the maze.
bool isPCAPreferred(int x, int y, int direction) {
    // Partition 1: Bottom-Left (0-7, 0-7) -> Prefer North (0) and East (1): If the robot is in the bottom-left quadrant of the maze, the center is up and to the right. Therefore, North (0) and East (1) are the "preferred" directions.
    if (x <= 7 && y <= 7) return (direction == 0 || direction == 1);
    // Partition 2: Bottom-Right (8-15, 0-7) -> Prefer North (0) and West (3)
    if (x >= 8 && y <= 7) return (direction == 0 || direction == 3);
    // Partition 3: Top-Left (0-7, 8-15) -> Prefer South (2) and East (1)
    if (x <= 7 && y >= 8) return (direction == 2 || direction == 1);
    // Partition 4: Top-Right (8-15, 8-15) -> Prefer South (2) and West (3)
    if (x >= 8 && y >= 8) return (direction == 2 || direction == 3);
    return false;
}

// --- FLOODFILL / POTENTIAL ENGINE ---

void updateDistances(const vector<pair<int, int>>& targets, Phase phase) {
    //Takes a list of targets and phase(center or start depending on the run) and resets the entire maze to inf
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) maze[i][j].dist = 255;
    //breadth-first search that sets target cells to 0 and pushes those target cells into the queue to start the search
    queue<pair<int, int>> q;
    for (auto& t : targets) { maze[t.first][t.second].dist = 0; q.push(t); }
    //Starts a loop that runs until the queue is empty. It grabs the first cell in the queue (curr) and removes it from the queue (q.pop()), then loops through the 4 directions (N, E, S, W) from the current cell. It checks the robot's memory to see if there is NO wall in that direction.
    while (!q.empty()) {
        auto curr = q.front(); q.pop();
        for (int i = 0; i < 4; i++) {
            if (!maze[curr.first][curr.second].walls[i]) {
                int nx = curr.first + dx[i], ny = curr.second + dy[i];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    //If the robot is in its final "Fast Run" phase, it refuses to pathfind through cells it hasn't visited yet. This ensures the speedrun only uses paths that are 100% known to be safe.
                    if (phase == FAST_RUN && !maze[nx][ny].visited) continue;
                    if (maze[nx][ny].dist == 255) {
                        //If the neighbor cell's distance is still 255 (meaning the BFS hasn't evaluated it yet), it updates the neighbor's distance to be exactly 1 higher than the current cell. It then pushes the neighbor into the queue so the BFS will expand outward from there.
                        maze[nx][ny].dist = maze[curr.first][curr.second].dist + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
}


//---SENSOR READING AND MOVEMENT--
bool markWalls() {
    bool changed = false;
    //calculates absolute directions based on orientation
    int f = facing, r = (facing + 1) % 4, l = (facing + 3) % 4;
    //lambda fx that marks a wall(an the opposite wall on the neighbouring cell) as true in memory and draws it on the simulator UI
    auto addWall = [&](int x, int y, int d) {
        //if wall not in memory
        if (!maze[x][y].walls[d]){
            maze[x][y].walls[d] = true;
            API::setWall(x, y, "nesw"[d]);
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) maze[nx][ny].walls[(d+2)%4] = true;
            changed = true;
        }       
    };
    //gets sensor readings from API
    if (API::wallFront()) addWall(pos.first, pos.second, f);
    if (API::wallRight()) addWall(pos.first, pos.second, r);
    if (API::wallLeft())  addWall(pos.first, pos.second, l);
    return changed;
}
//Helper fxn to turn the robot
void turnTo(Orientation target) {
    while(facing != target) {
        if((facing + 1) % 4 == target) { API::turnRight(); facing = static_cast<Orientation>((facing + 1) % 4); }
        else { API::turnLeft(); facing = static_cast<Orientation>((facing + 3) % 4); }
    }
}


//---PROGRAM START---
int main() {
    //center and goal defined
    vector<pair<int, int>> center = {{7,7}, {7,8}, {8,7}, {8,8}}, start = {{0,0}};
    Phase currentPhase = SEARCH_GOAL;
    bool mapUpdated = true; //to track if floodfill should be run
    //primary infinite loop tat drives the robot. Every step, it marks its current cell as visited in memory, and colors the tile Blue ('B') in the simulator. If the robot is in the search phases, it stops to read sensors and map walls. If it's doing the final fast run, it skips reading sensors to save time, relying entirely on its memory.
    while (currentPhase != DONE) {
        maze[pos.first][pos.second].visited = true;
        API::setColor(pos.first, pos.second, 'B');
        if (currentPhase != FAST_RUN){
            if (markWalls()) mapUpdated = true;
        }
        //ternary operator to decide the target. If it's searching for the start, target is start. Otherwise, target is center. It then runs the updateDistances floodfill to calculate a "gradient" of numbers flowing from the target down to the robot.
        vector<pair<int, int>> targets = (currentPhase == SEARCH_START) ? start : center;
        if (mapUpdated){
            updateDistances(targets, currentPhase);
            mapUpdated = false;
        }
        //Checks if goal reached and switches phase
        if (maze[pos.first][pos.second].dist == 0) {
            //floodfill update when targets change
            if (currentPhase == SEARCH_GOAL) { currentPhase = SEARCH_START; mapUpdated=true; continue; }
            else if (currentPhase == SEARCH_START) { currentPhase = FAST_RUN; mapUpdated=true;continue; }
            else { currentPhase = DONE; break; }
        }

        // --- PCA-BASED DIRECTION DECISION ---
        int bestDir = -1;
        int minDist = 255;
        bool preferredMatch = false;
        bool straightMatch = false;//tracks if best move is straight line
        for (int i = 0; i < 4; i++) {
            //Loops through the 4 neighboring directions. If there is no wall, it calculates the neighbor's coordinates and checks that they are inside the maze bounds.
            if (!maze[pos.first][pos.second].walls[i]) {
                int nx = pos.first + dx[i], ny = pos.second + dy[i];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (currentPhase == FAST_RUN && !maze[nx][ny].visited) continue;
                    int d = maze[nx][ny].dist;
                    bool pcaIdeal = isPCAPreferred(pos.first, pos.second, i);
                    bool isStraight = (i == facing);
                    // Decision Logic: Must be a shorter distance than current cell, if distances are equal, pick the one that matches PCA Partition bias, If still equal, prefer going straight
                    if (d < minDist) {
                        minDist = d;
                        bestDir = i;
                        preferredMatch = pcaIdeal;
                        straightMatch = isStraight;
                    } else if (d == minDist) {
                        if(!straightMatch && isStraight){
                            bestDir = i;
                            straightMatch = true;
                            preferredMatch = pcaIdeal;
                        } else if (straightMatch == isStraight){
                            if (!preferredMatch && pcaIdeal){
                                bestDir = i;
                                preferredMatch = true;
                            }
                        }
                    }
                }
            }
        }
        //After checking all 4 directions, as long as a valid move was found (bestDir != -1), the robot physically turns to face that direction, physically drives forward 1 tile, and updates its internal X/Y pos variables to match its new physical location. The while loop then repeats.
        if (bestDir == -1) {
            API::log("ERROR: No path found! Dead end or target unreachable.");
            break; 
        }
            turnTo(static_cast<Orientation>(bestDir));
            API::moveForward();
            pos.first += dx[bestDir]; pos.second += dy[bestDir];
    }
    return 0;
}


/* ---IMPROVEMENTS---
-try to go home instead of exiting the loop completely
*/