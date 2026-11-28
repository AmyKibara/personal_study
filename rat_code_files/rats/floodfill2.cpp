//not to goal--score 524.7
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// --- MMS API Wrapper ---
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
};

const int N = 16;
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct Cell {
    int x, y;
    int distance;
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
};

Cell maze[N][N];
Orientation facing = NORTH; // MMS starts at (0,0) facing North

// Strictly mapped: 0:North, 1:East, 2:South, 3:West
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

void floodFill() {
    // 1. Reset all distances to a high value
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].distance = 255; 
        }
    }

    queue<pair<int, int>> q;
    
    // 2. Set the 2x2 center as the goal (standard Micromouse)
    int goals[4][2] = {{7,7}, {7,8}, {8,7}, {8,8}};
    for(auto& g : goals) {
        maze[g[0]][g[1]].distance = 0;
        q.push({g[0], g[1]});
    }

    // 3. Propagate the flood outward
    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();

        for (int dir = 0; dir < 4; dir++) {
            // If there is NO wall in this direction in our memory
            if (!maze[curr.first][curr.second].walls[dir]) {
                int nx = curr.first + dx[dir];
                int ny = curr.second + dy[dir];

                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (maze[nx][ny].distance == 255) {
                        maze[nx][ny].distance = maze[curr.first][curr.second].distance + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }

    // Update text in simulator for visual debugging
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j].distance != 255)
                API::setText(i, j, to_string(maze[i][j].distance));
        }
    }
}

void turnToFace(Orientation targetDir) {
    while (facing != targetDir) {
        int diff = (targetDir - facing + 4) % 4;
        if (diff == 1 || diff == 2) { 
            API::turnRight();
            facing = static_cast<Orientation>((facing + 1) % 4);
        } else {
            API::turnLeft();
            facing = static_cast<Orientation>((facing + 3) % 4);
        }
    }
}

void updateWalls(int x, int y) {
    int absFront = facing;
    int absRight = (facing + 1) % 4;
    int absLeft  = (facing + 3) % 4;

    auto setWall = [&](int cx, int cy, int dir) {
        maze[cx][cy].walls[dir] = true;
        int nx = cx + dx[dir];
        int ny = cy + dy[dir];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            maze[nx][ny].walls[(dir + 2) % 4] = true;
        }
    };

    if (API::wallFront()) setWall(x, y, absFront);
    if (API::wallRight()) setWall(x, y, absRight);
    if (API::wallLeft())  setWall(x, y, absLeft);
}

int main() {
    // Initialize Maze
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            for (int d = 0; d < 4; d++) maze[i][j].walls[d] = false;
            // Pre-fill boundary walls
            if (i == 0)   maze[i][j].walls[WEST]  = true;
            if (i == N-1) maze[i][j].walls[EAST]  = true;
            if (j == 0)   maze[i][j].walls[SOUTH] = true;
            if (j == N-1) maze[i][j].walls[NORTH] = true;
        }
    }

    int curX = 0, curY = 0;

    while (true) {
        // Sense and update internal wall map
        updateWalls(curX, curY);

        // Run Flood Fill to recalculate distances based on new walls
        floodFill();

        // Check if goal reached
        if (maze[curX][curY].distance == 0) break;

        // Choose the neighbor with the smallest distance
        int bestDir = -1;
        int minDistance = 255;

        for (int dir = 0; dir < 4; dir++) {
            if (!maze[curX][curY].walls[dir]) {
                int nx = curX + dx[dir];
                int ny = curY + dy[dir];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (maze[nx][ny].distance < minDistance) {
                        minDistance = maze[nx][ny].distance;
                        bestDir = dir;
                    }
                }
            }
        }

        if (bestDir != -1) {
            turnToFace(static_cast<Orientation>(bestDir));
            API::moveForward();
            curX += dx[bestDir];
            curY += dy[bestDir];
        } else {
            cerr << "Dead end or error!" << endl;
            break;
        }
    }

    cerr << "Goal reached successfully!" << endl;
    return 0;
}