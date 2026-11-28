#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* PLEDGE ALGORITHM 
The Pledge algorithm is an obstacle-avoidance algorithm that relies on a chosen direction and a "turn counter". 
When an obstacle is hit, the robot follows the wall (using the Right-Hand Rule) and tracks its rotations 
(+1 for right, -1 for left). It stops wall-following ONLY when the turn counter returns to 0 AND it is 
facing the target direction again. This prevents it from getting trapped in "G" shaped traps.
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
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
    static void log(string text) { cout << "log " << text << endl; }
};

// --- GLOBAL VARIABLES ---
enum Phase { SEARCH_GOAL, SEARCH_START, FAST_RUN, DONE };
enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };
enum Move { FORWARD, LEFT, RIGHT };

int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 

Orientation facing = NORTH;
pair<int, int> pos = {0, 0};
vector<Move> fastPath; // Records raw movements for the fast run

// --- HELPER FUNCTIONS ---

// Executes a move, updates internal coordinates/orientation, and optionally records it for the Fast Run
void executeMove(Move m, bool record) {
    if (m == FORWARD) {
        API::moveForward();
        pos.first += dx[facing];
        pos.second += dy[facing];
    } else if (m == RIGHT) {
        API::turnRight();
        facing = static_cast<Orientation>((facing + 1) % 4);
    } else if (m == LEFT) {
        API::turnLeft();
        facing = static_cast<Orientation>((facing + 3) % 4);
    }
    
    if (record) fastPath.push_back(m);
    API::setText(pos.first, pos.second, to_string(pos.first) + "," + to_string(pos.second));
}

// Checks if the robot is currently standing inside the target zone
bool isAtTarget(int tx1, int tx2, int ty1, int ty2) {
    return (pos.first >= tx1 && pos.first <= tx2 && pos.second >= ty1 && pos.second <= ty2);
}

// --- PROGRAM START ---
int main() {
    Phase currentPhase = SEARCH_GOAL;
    
    // Pledge Algorithm State Variables
    int turnCounter = 0;
    bool wallFollowing = false;
    Orientation targetDir = NORTH;

    // Target coordinates for Center
    int goalX1 = 7, goalX2 = 8, goalY1 = 7, goalY2 = 8;
    // Target coordinates for Start
    int startX = 0, startY = 0;

    API::log("PHASE: SEARCH GOAL");

    // Primary infinite loop that drives the robot
    while (currentPhase != DONE) {
        
        // --- PHASE TRANSITION LOGIC ---
        if (currentPhase == SEARCH_GOAL && isAtTarget(goalX1, goalX2, goalY1, goalY2)) {
            currentPhase = SEARCH_START;
            wallFollowing = false;
            turnCounter = 0;
            API::log("PHASE: RETURNING");
            continue;
        } 
        else if (currentPhase == SEARCH_START && isAtTarget(startX, startX, startY, startY)) {
            currentPhase = FAST_RUN;
            API::log("PHASE: FAST RUN");
            
            // Re-align to North before starting the replay sequence
            while (facing != NORTH) executeMove(RIGHT, false);
            continue;
        }

        // --- FAST RUN LOGIC ---
        if (currentPhase == FAST_RUN) {
            for (Move m : fastPath) {
                executeMove(m, false);
                API::setColor(pos.first, pos.second, 'G');
            }
            currentPhase = DONE;
            break;
        }

        // --- PLEDGE ALGORITHM ENGINE (Search & Return) ---
        bool recordPath = (currentPhase == SEARCH_GOAL); // Only record path on the way to the goal

        if (!wallFollowing) {
            API::setColor(pos.first, pos.second, 'C'); // Cyan for direct pathing
            
            // 1. Determine preferred direction toward the active target
            int tX1 = (currentPhase == SEARCH_START) ? startX : goalX1;
            int tX2 = (currentPhase == SEARCH_START) ? startX : goalX2;
            int tY1 = (currentPhase == SEARCH_START) ? startY : goalY1;
            int tY2 = (currentPhase == SEARCH_START) ? startY : goalY2;

            if (pos.second < tY1) targetDir = NORTH;
            else if (pos.second > tY2) targetDir = SOUTH;
            else if (pos.first < tX1) targetDir = EAST;
            else if (pos.first > tX2) targetDir = WEST;

            // 2. Align to target direction
            if (facing != targetDir) {
                executeMove(RIGHT, recordPath);
                turnCounter++;
            } 
            // 3. Move forward if clear
            else if (!API::wallFront()) {
                executeMove(FORWARD, recordPath);
                turnCounter = 0; // Reset counter when freely moving on preferred heading
            } 
            // 4. Hit a wall! Initiate Right-Hand wall follow
            else {
                wallFollowing = true;
                executeMove(LEFT, recordPath);
                turnCounter--;
            }
        } 
        else {
            // WALL FOLLOWING (Right-Hand Rule)
            API::setColor(pos.first, pos.second, 'M'); // Magenta for wall-following

            // Check Pledge termination condition: Counter is 0 AND we are facing the preferred heading
            if (turnCounter == 0 && facing == targetDir && !API::wallFront()) {
                wallFollowing = false;
                continue; // Skip the rest of the loop to immediately resume direct pathing
            }

            // Follow the right wall
            if (!API::wallRight()) { 
                // Right is open: Turn right and step forward
                executeMove(RIGHT, recordPath); 
                turnCounter++; 
                executeMove(FORWARD, recordPath); 
            }
            else if (!API::wallFront()) { 
                // Right is blocked, Front is open: Step forward
                executeMove(FORWARD, recordPath); 
            }
            else { 
                // Front and Right blocked: Turn left
                executeMove(LEFT, recordPath); 
                turnCounter--; 
            }
        }
    }

    return 0;
}

/* ---IMPROVEMENTS---
- Path Optimization: Currently, the "Fast Run" blindly replays the `fastPath` vector. Because Pledge wanders and loops during wall-following, the Fast Run will replay all of those loops and dead-ends. You could implement a path-smoothing function that removes sequential loops (e.g. replacing LEFT, LEFT, LEFT with RIGHT, or canceling out forward-and-back movements).
- Integration: Add a simplified `maze[N][N]` array memory just to track walls, allowing the robot to transition from Pledge to a Flood-fill Fast-Run.
*/