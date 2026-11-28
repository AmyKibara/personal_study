#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
//not to home, 518.1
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
const int INF = 10000;
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct Cell {
    int x, y;
    int cost; 
    bool walls[4]; 
};

Cell maze[N][N];
Orientation facing = NORTH;
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// Penalty for turning (Experiment with this value!)
const int TURN_PENALTY = 2; 

struct Node {
    int x, y;
    int current_cost;
    Orientation dir;
    bool operator>(const Node& other) const { return current_cost > other.current_cost; }
};

// Cost-Based Flood Fill (Dijkstra-lite)
void costFloodFill() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) maze[i][j].cost = INF;
    }

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    // Goals (Center 2x2)
    int goals[4][2] = {{7,7}, {7,8}, {8,7}, {8,8}};
    for(auto& g : goals) {
        maze[g[0]][g[1]].cost = 0;
        // We push goals with all possible orientations because we are flooding BACKWARDS
        for(int d=0; d<4; d++) pq.push({g[0], g[1], 0, (Orientation)d});
    }

    while (!pq.empty()) {
        Node top = pq.top();
        pq.pop();

        if (top.current_cost > maze[top.x][top.y].cost) continue;

        for (int moveDir = 0; moveDir < 4; moveDir++) {
            // Check if there is a wall between current and neighbor
            // Since we flood backwards, we check if neighbor has a wall in moveDir
            int nx = top.x + dx[moveDir];
            int ny = top.y + dy[moveDir];

            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                // Direction to get from neighbor to current is (moveDir + 2) % 4
                if (!maze[nx][ny].walls[(moveDir + 2) % 4]) {
                    int moveCost = 1;
                    // If neighbor would have to turn to reach this cell, add penalty
                    if (top.dir != moveDir) moveCost += TURN_PENALTY;

                    if (maze[nx][ny].cost > top.current_cost + moveCost) {
                        maze[nx][ny].cost = top.current_cost + moveCost;
                        pq.push({nx, ny, maze[nx][ny].cost, (Orientation)moveDir});
                        API::setText(nx, ny, to_string(maze[nx][ny].cost));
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
        int nx = cx + dx[dir], ny = cy + dy[dir];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) maze[nx][ny].walls[(dir + 2) % 4] = true;
    };

    if (API::wallFront()) setWall(x, y, absFront);
    if (API::wallRight()) setWall(x, y, absRight);
    if (API::wallLeft())  setWall(x, y, absLeft);
}

int main() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int d = 0; d < 4; d++) maze[i][j].walls[d] = false;
            if (i == 0) maze[i][j].walls[WEST] = true;
            if (i == N-1) maze[i][j].walls[EAST] = true;
            if (j == 0) maze[i][j].walls[SOUTH] = true;
            if (j == N-1) maze[i][j].walls[NORTH] = true;
        }
    }

    int curX = 0, curY = 0;
    while (true) {
        updateWalls(curX, curY);
        costFloodFill();

        if (maze[curX][curY].cost == 0) break;

        int bestDir = -1;
        int minCost = INF;

        for (int dir = 0; dir < 4; dir++) {
            if (!maze[curX][curY].walls[dir]) {
                int nx = curX + dx[dir], ny = curY + dy[dir];
                int totalMoveCost = maze[nx][ny].cost + (dir == facing ? 0 : TURN_PENALTY);
                if (totalMoveCost < minCost) {
                    minCost = totalMoveCost;
                    bestDir = dir;
                }
            }
        }

        if (bestDir != -1) {
            turnToFace(static_cast<Orientation>(bestDir));
            API::moveForward();
            curX += dx[bestDir]; curY += dy[bestDir];
        } else break;
    }
    return 0;
}