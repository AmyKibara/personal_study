#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

/** * --- CONFIGURATION ---
 */
const int SIZE = 16;
const int INF = 255; // Represents an unreachably far distance

// Directional vectors: 0:N, 1:E, 2:S, 3:W
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

/** * --- GLOBAL STATE ---
 */
int dist[SIZE][SIZE];
bool walls[SIZE][SIZE][4]; 
bool visited[SIZE][SIZE];
int curX = 0, curY = 0, curDir = 0; 

enum Phase { SEARCH_GOAL, SEARCH_START, FAST_RUN };

/** * --- SIMULATOR API ---
 */
class API {
public:
    static bool wallFront() { cout << "wallFront" << endl; string res; cin >> res; return res == "true"; }
    static bool wallRight() { cout << "wallRight" << endl; string res; cin >> res; return res == "true"; }
    static bool wallLeft()  { cout << "wallLeft"  << endl; string res; cin >> res; return res == "true"; }
    
    static void moveForward() { cout << "moveForward" << endl; string res; cin >> res; }
    static void turnRight()   { cout << "turnRight"   << endl; string res; cin >> res; }
    static void turnLeft()    { cout << "turnLeft"    << endl; string res; cin >> res; }
    
    static void setText(int x, int y, string text) { cout << "setText " << x << " " << y << " " << text << endl; }
    static void setWall(int x, int y, char dir)    { cout << "setWall " << x << " " << y << " " << dir << endl; }
    static void log(string text) { cerr << "log " << text << endl; }
};

/** * --- LOGIC FUNCTIONS ---
 */

// Updates the wall map for the current cell AND its neighbor (reciprocal)
void updateWalls() {
    auto setWall = [](int x, int y, int d) {
        walls[x][y][d] = true;
        API::setWall(x, y, "nesw"[d]);
        int nx = x + dx[d], ny = y + dy[d];
        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) 
            walls[nx][ny][(d + 2) % 4] = true; 
    };

    if (API::wallFront()) setWall(curX, curY, curDir);
    if (API::wallRight()) setWall(curX, curY, (curDir + 1) % 4);
    if (API::wallLeft())  setWall(curX, curY, (curDir + 3) % 4);
}

// Calculates distances from targets using Breadth-First Search
void floodFill(const vector<pair<int, int>>& targets, Phase phase) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) dist[i][j] = INF;

    queue<pair<int, int>> q;
    for (auto g : targets) {
        dist[g.first][g.second] = 0;
        q.push(g);
    }

    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            if (!walls[curr.first][curr.second][i]) {
                int nx = curr.first + dx[i], ny = curr.second + dy[i];
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && dist[nx][ny] == INF) {
                    // Safety: During Fast Run, don't route through unvisited cells
                    if (phase == FAST_RUN && !visited[nx][ny]) continue;

                    dist[nx][ny] = dist[curr.first][curr.second] + 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    // Update simulator UI
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) API::setText(i, j, to_string(dist[i][j]));
}

// Logic to move the bot to a specific target direction
void executeMove(int bestDir) {
    int turn = (bestDir - curDir + 4) % 4;
    if (turn == 1) { API::turnRight(); }
    else if (turn == 2) { API::turnRight(); API::turnRight(); }
    else if (turn == 3) { API::turnLeft(); }
    
    curDir = bestDir;
    API::moveForward();
    curX += dx[curDir];
    curY += dy[curDir];
    visited[curX][curY] = true;
}

/** * --- MAIN LOOP ---
 */
int main() {
    vector<pair<int, int>> center = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> start  = {{0, 0}};
    Phase currentPhase = SEARCH_GOAL;
    visited[0][0] = true;

    while (true) {
        // Only sense walls during search phases to save time
        if (currentPhase != FAST_RUN) updateWalls();

        vector<pair<int, int>> targets = (currentPhase == SEARCH_START) ? start : center;
        floodFill(targets, currentPhase);

        // Goal check
        if (dist[curX][curY] == 0) {
            if (currentPhase == SEARCH_GOAL) {
                currentPhase = SEARCH_START;
                API::log("Switching: Heading back to start.");
                continue;
            } else if (currentPhase == SEARCH_START) {
                currentPhase = FAST_RUN;
                API::log("Switching: Initializing Fast Run.");
                continue;
            } else {
                API::log("Mission Complete.");
                break;
            }
        }

        // Pathfinding: Select the neighbor with the lowest distance
        int bestDir = -1;
        int minDist = INF;
        int leastTurnCost = 2; // Preference for straight paths

        for (int i = 0; i < 4; i++) {
            if (!walls[curX][curY][i]) {
                int nx = curX + dx[i], ny = curY + dy[i];
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                    int cellDist = dist[nx][ny];
                    int turnCost = (i == curDir) ? 0 : 1;

                    // Decision logic: prioritize distance, then turns as a tie-breaker
                    if (cellDist < minDist || (cellDist == minDist && turnCost < leastTurnCost)) {
                        minDist = cellDist;
                        leastTurnCost = turnCost;
                        bestDir = i;
                    }
                }
            }
        }

        if (bestDir != -1) {
            executeMove(bestDir);
        } else {
            // "Panic" logic: if stuck, perform a 180 to re-evaluate the map
            API::log("STUCK: Performing 180-turn.");
            API::turnRight(); API::turnRight();
            curDir = (curDir + 2) % 4;
        }
    }
    return 0;
}