#include <iostream>
#include <vector>
#include <string> 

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
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
    static void log(string text) { cout << "log " << text << endl; }
};

enum Orientation { NORTH=0, EAST=1, SOUTH=2, WEST=3 };

int currentX = 0;
int currentY = 0;
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0}; 
Orientation facing = NORTH; 
int turnCounter = 0; 

void stepForward() {
    API::moveForward();
    currentX += dx[facing];
    currentY += dy[facing];
}

void turnRight() {
    API::turnRight();
    facing = static_cast<Orientation>((facing + 1) % 4);
    turnCounter++; 
}

void turnLeft() {
    API::turnLeft();
    facing = static_cast<Orientation>((facing + 3) % 4);
    turnCounter--; 
}

int main() {
    API::log("Starting the Stable Pledge Algorithm...");
    Orientation targetDir = NORTH; 
    bool wallFollowing = false;

    while (true) {
        // --- 1. CHECK GOAL ---
        if ((currentX == 7 || currentX == 8) && (currentY == 7 || currentY == 8)) {
            API::log("Center Reached!");
            API::setColor(currentX, currentY, 'Y'); 
            break;
        }

        API::setText(currentX, currentY, to_string(turnCounter));
        
        if (!wallFollowing) {
            API::setColor(currentX, currentY, 'C'); // Cyan: Seeking

            // 1. Update Target Direction (Only when not following a wall)
            if (currentY < 7) targetDir = NORTH;
            else if (currentY > 8) targetDir = SOUTH;
            else if (currentX < 7) targetDir = EAST;
            else if (currentX > 8) targetDir = WEST;

            // 2. Face Target
            if (facing != targetDir) {
                // Determine quickest turn
                int diff = (targetDir - facing + 4) % 4;
                if (diff == 3) turnLeft();
                else turnRight();
                continue; 
            }

            // 3. Move or Start Following
            if (!API::wallFront()) {
                stepForward();
                turnCounter = 0; // Keep counter clean while moving straight
            } else {
                API::log("Hit Wall: Entering Wall Following Mode");
                wallFollowing = true;
                // Important: Turn so the wall is on our RIGHT
                turnLeft(); 
            }
        } else {
            API::setColor(currentX, currentY, 'M'); // Magenta: Following

            // EXIT CONDITION: Net rotation is 0 AND we face target AND path is clear
            // AND we aren't literally touching the wall we just tried to follow
            if (turnCounter == 0 && facing == targetDir && !API::wallFront()) {
                wallFollowing = false;
                API::log("Pledge Exit: Path to target clear.");
                continue;
            }

            // Standard Right-Wall Follower
            if (!API::wallRight()) {
                turnRight();
                stepForward();
            } else if (!API::wallFront()) {
                stepForward();
            } else {
                turnLeft();
            }
        }
    }
    return 0;
}