//wall follower
#include <iostream>
#include <vector>
#include <string> 

using namespace std;
//Tremaux algorithm-used depth first search with backtracking and loop detection. Always takes the least visited path, and marks paths with "breadcrumbs" to detect loops. Guarantees a solution in any solvable maze, but can be slow due to wandering and backtracking.
// --- SIMULATOR COMMS ---
// This class acts as a wrapper to talk to the Micromouse Simulator (MMS).
// It prints a command to stdout, and the simulator replies to stdin.
class API {
public:
    static bool wallFront() { cout << "wallFront" << endl; string res; cin >> res; return res == "true"; }
    static bool wallRight() { cout << "wallRight" << endl; string res; cin >> res; return res == "true"; }
    static bool wallLeft() { cout << "wallLeft" << endl; string res; cin >> res; return res == "true"; }
    static void moveForward() { cout << "moveForward" << endl; string res; cin >> res; }
    static void turnRight() { cout << "turnRight" << endl; string res; cin >> res; }
    static void turnLeft() { cout << "turnLeft" << endl; string res; cin >> res; }
    
    // Visual Functions to make the simulator look nice
    static void setText(int x, int y, string text) { cout << "setText " << x << " " << y << " " << text << endl; }
    static void setWall(int x, int y, char direction) { cout << "setWall " << x << " " << y << " " << direction << endl; }
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
    static void log(string text) { cout << "log " << text << endl; }
};

// --- DATA STRUCTURES ---
// Directions mapped to integers for easy math
enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };

// Represents a single square in the 16x16 maze
struct Cell {
    int x, y;
    int marks;     // The "Breadcrumbs" left on the floor to track visits
    bool walls[4]; // Array to remember if a wall exists at N, E, S, W
    
    Cell(int x=0, int y=0) : x(x), y(y), marks(0) {
        walls[0] = walls[1] = walls[2] = walls[3] = false;
    }
};

// --- GLOBAL VARIABLES ---
const int N = 16;       // Standard Micromouse maze size
Cell maze[N][N];        // The robot's internal map

// Coordinate modifiers for moving North, East, South, West
// Example: Moving East (index 1) adds 1 to X and 0 to Y.
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH; // Robot always starts facing North

// --- FUNCTIONS ---

// Updates the internal map with a new wall and tells the simulator to draw it
void markWall(int x, int y, int d) {
    if (x >= 0 && x < N && y >= 0 && y < N) {
        maze[x][y].walls[d] = true; // Mark wall in current cell
        API::setWall(x, y, "nesw"[d]); // Visual update
        
        // Also mark the opposite wall of the neighboring cell
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(d + 2) % 4] = true; 
        }
    }
}

// Determines the shortest sequence of turns to face a new direction
void turnToFace(Orientation targetDir) {
    while(facing != targetDir) {
        if((facing + 1) % 4 == targetDir) { // Target is 90 deg right
            API::turnRight();
            facing = static_cast<Orientation>((facing + 1) % 4);
        } else if ((facing + 2) % 4 == targetDir) { // Target is 180 deg behind
            API::turnRight();
            API::turnRight();
            facing = targetDir;
        } else { // Target is 90 deg left
            API::turnLeft();
            facing = static_cast<Orientation>((facing + 3) % 4);
        }
    }
}

// --- MAIN LOOP ---
int main() {
    API::log("Starting Trémaux's Smart Wall Follower...");
    
    // Initialize maze coordinates
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            maze[i][j].x = i; maze[i][j].y = j;
        }
    }

    pair<int,int> currentPos = {0,0}; // Bottom left corner
    // The ultimate goal of Micromouse: reach any of the 4 center squares
    vector<pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}}; 
    
    bool atGoal = false;

    // Explore until the center is found
    while (!atGoal) {
        
        // --- 1. SENSE ---
        // Calculate absolute directions based on where the robot is facing
        int absFront = facing;
        int absRight = (facing + 1) % 4;
        int absLeft  = (facing + 3) % 4;

        // If sensors detect a wall, update the map
        if (API::wallFront()) markWall(currentPos.first, currentPos.second, absFront);
        if (API::wallRight()) markWall(currentPos.first, currentPos.second, absRight);
        if (API::wallLeft())  markWall(currentPos.first, currentPos.second, absLeft);

        // --- 2. CHECK GOAL ---
        for(auto& t : centerGoals) {
            if (currentPos.first == t.first && currentPos.second == t.second) {
                atGoal = true; 
                break;
            }
        }
        
        if (atGoal) {
            API::log("Goal reached! The maze is solved.");
            API::setColor(currentPos.first, currentPos.second, 'Y'); // Paint Goal Yellow
            break; // Stop the robot
        }

        // --- 3. DROP BREADCRUMB ---
        maze[currentPos.first][currentPos.second].marks++; // Increment visit count
        int currentMarks = maze[currentPos.first][currentPos.second].marks;
        
        // Update Simulator Visuals based on visits
        API::setText(currentPos.first, currentPos.second, to_string(currentMarks));
        if (currentMarks == 1) API::setColor(currentPos.first, currentPos.second, 'G'); // Green = Explored once
        if (currentMarks >= 2) API::setColor(currentPos.first, currentPos.second, 'R'); // Red = Explored multiple times (likely a dead end loop)

        // --- 4. TRÉMAUX LOGIC: Find next step ---
        int bestDir = -1;
        int minMarks = 1000; // Start with an arbitrarily high number

        // Priority array: Try Straight, then Right, then Left, then Back up
        int dirPriority[4] = {
            facing,                 // 1. Front
            (facing + 1) % 4,       // 2. Right
            (facing + 3) % 4,       // 3. Left
            (facing + 2) % 4        // 4. Back (U-turn)
        };

        // Evaluate the 4 surrounding cells
        for (int i = 0; i < 4; i++) {
            int d = dirPriority[i];
            
            // Only consider directions that are not blocked by a wall
            if (!maze[currentPos.first][currentPos.second].walls[d]) {
                int nx = currentPos.first + dx[d];
                int ny = currentPos.second + dy[d];
                
                // Ensure we don't look outside the maze bounds
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    int neighborMarks = maze[nx][ny].marks;
                    
                    // Core Logic: Always pick the path with the FEWEST visits.
                    // Because of 'dirPriority', ties are broken by going Straight > Right > Left.
                    if (neighborMarks < minMarks) {
                        minMarks = neighborMarks;
                        bestDir = d;
                    }
                }
            }
        }

        // --- 5. ACT ---
        if (bestDir != -1) {
            turnToFace(static_cast<Orientation>(bestDir)); // Turn robot
            API::moveForward();                            // Move robot
            
            // Update internal coordinates
            currentPos.first += dx[bestDir];
            currentPos.second += dy[bestDir];
        } else {
            // Safety catch: Should only trigger if a 1x1 box is drawn around the robot
            API::log("FATAL ERROR: Completely trapped.");
            break;
        }
    }

    return 0;
}