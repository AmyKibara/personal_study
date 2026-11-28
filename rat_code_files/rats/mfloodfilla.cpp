//not back to home, score 529.1

#include <iostream>
#include <vector>
#include <string>
#include <stack>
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
    int dist;
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
};

Cell maze[N][N];
Orientation facing = NORTH;

// Coordinate Mapping: N(+y), E(+x), S(-y), W(-x)
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// Helper: Returns the minimum distance among neighbors that are NOT blocked by a wall
int getMinNeighborDist(int x, int y) {
    int minDist = 255;
    for (int dir = 0; dir < 4; dir++) {
        if (!maze[x][y].walls[dir]) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                if (maze[nx][ny].dist < minDist) minDist = maze[nx][ny].dist;
            }
        }
    }
    return minDist;
}

// Modified Floodfill: Propagates distance changes using a stack
void modifiedFlood(int startX, int startY) {
    stack<pair<int, int>> s;
    s.push({startX, startY});

    while (!s.empty()) {
        pair<int, int> curr = s.top();
        s.pop();
        int cx = curr.first;
        int cy = curr.second;

        // The center 2x2 goals are always distance 0 and never change
        if ((cx == 7 || cx == 8) && (cy == 7 || cy == 8)) continue;

        int minNeighbor = getMinNeighborDist(cx, cy);

        // If cell is inconsistent (violates D = min + 1), update and propagate
        if (maze[cx][cy].dist != minNeighbor + 1) {
            maze[cx][cy].dist = minNeighbor + 1;
            API::setText(cx, cy, to_string(maze[cx][cy].dist));

            // Neighbors might now be inconsistent because this cell changed
            for (int dir = 0; dir < 4; dir++) {
                if (!maze[cx][cy].walls[dir]) {
                    int nx = cx + dx[dir];
                    int ny = cy + dy[dir];
                    if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                        s.push({nx, ny});
                    }
                }
            }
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
            maze[nx][ny].walls[(dir + 2) % 4] = true; // Set shared wall in neighbor
        }
    };

    if (API::wallFront()) setWall(x, y, absFront);
    if (API::wallRight()) setWall(x, y, absRight);
    if (API::wallLeft())  setWall(x, y, absLeft);
}

int main() {
    // 1. Initialize Maze with Manhattan Distances to center (7,7)-(8,8)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            for (int d = 0; d < 4; d++) maze[i][j].walls[d] = false;
            
            // Boundary walls
            if (i == 0)   maze[i][j].walls[WEST]  = true;
            if (i == N-1) maze[i][j].walls[EAST]  = true;
            if (j == 0)   maze[i][j].walls[SOUTH] = true;
            if (j == N-1) maze[i][j].walls[NORTH] = true;

            int distToX = min(abs(i - 7), abs(i - 8));
            int distToY = min(abs(j - 7), abs(j - 8));
            maze[i][j].dist = distToX + distToY;
            API::setText(i, j, to_string(maze[i][j].dist));
        }
    }

    int curX = 0, curY = 0;

    while (maze[curX][curY].dist != 0) {
        // Mark visited cell visually
        API::setColor(curX, curY, 'G');

        // Sense walls and update the map
        updateWalls(curX, curY);
        
        // Trigger Modified Floodfill update starting from the current cell
        modifiedFlood(curX, curY);

        // Movement: Select neighbor with the smallest distance
        int bestDir = -1;
        int minDist = 255;

        for (int dir = 0; dir < 4; dir++) {
            if (!maze[curX][curY].walls[dir]) {
                int nx = curX + dx[dir];
                int ny = curY + dy[dir];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                    if (maze[nx][ny].dist < minDist) {
                        minDist = maze[nx][ny].dist;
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
            cerr << "Critical Error: Mouse trapped!" << endl;
            break;
        }
    }

    API::setColor(curX, curY, 'B'); // Mark goal in Blue
    cerr << "Success: Reached the center!" << endl;
    return 0;
}