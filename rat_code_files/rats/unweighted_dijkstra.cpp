#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <string>
#include <algorithm>
#include <utility>

using namespace std;

// --- API Wrapper for MMS ---
class API {
public:
    static bool wallFront() { cout << "wallFront" << endl; string res; cin >> res; return res == "true"; }
    static bool wallRight() { cout << "wallRight" << endl; string res; cin >> res; return res == "true"; }
    static bool wallLeft() { cout << "wallLeft" << endl; string res; cin >> res; return res == "true"; }
    static void moveForward() { cout << "moveForward" << endl; string res; cin >> res; }
    static void turnRight() { cout << "turnRight" << endl; string res; cin >> res; }
    static void turnLeft() { cout << "turnLeft" << endl; string res; cin >> res; }
    static void setText(int x, int y, string text) { cout << "setText " << x << " " << y << " " << text << endl; }
};

const int N = 16;
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct Cell {
    int x, y;
    int dist;
    pair<int, int> parent;
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W
    Cell() : dist(1000), parent({-1, -1}) {
        for (int i = 0; i < 4; i++) walls[i] = false;
    }
};

Cell maze[N][N];
Orientation facing = NORTH;
int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0};

// Checks if a position is within the center goal area
bool isGoal(int x, int y) {
    return (x == 7 || x == 8) && (y == 7 || y == 8);
}

void bfs(pair<int, int> start, bool toGoal) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].dist = 1000;
            maze[i][j].parent = {-1, -1};
        }
    }

    queue<pair<int, int>> q;
    maze[start.first][start.second].dist = 0;
    q.push(start);

    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();

        // If searching for goal, we stop when we hit any of the 4 goal cells
        if (toGoal && isGoal(curr.first, curr.second)) continue; 

        for (int dir = 0; dir < 4; dir++) {
            if (maze[curr.first][curr.second].walls[dir]) continue;

            int nx = curr.first + dx[dir];
            int ny = curr.second + dy[dir];

            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                if (maze[nx][ny].dist == 1000) {
                    maze[nx][ny].dist = maze[curr.first][curr.second].dist + 1;
                    maze[nx][ny].parent = curr;
                    q.push({nx, ny});
                }
            }
        }
    }
}

vector<pair<int, int>> getPath(pair<int, int> start, pair<int, int> target) {
    vector<pair<int, int>> path;
    pair<int, int> curr = target;
    while (curr != start && curr.first != -1) {
        path.push_back(curr);
        curr = maze[curr.first][curr.second].parent;
    }
    if (curr == start) path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

void turnToFace(Orientation targetDir) {
    while (facing != targetDir) {
        int diff = (targetDir - facing + 4) % 4;
        if (diff == 1) { API::turnRight(); facing = (Orientation)((facing + 1) % 4); }
        else { API::turnLeft(); facing = (Orientation)((facing + 3) % 4); }
    }
}

void updateWalls(int x, int y) {
    int f = facing, r = (facing + 1) % 4, l = (facing + 3) % 4;
    auto setW = [&](int cx, int cy, int d) {
        maze[cx][cy].walls[d] = true;
        int nx = cx + dx[d], ny = cy + dy[d];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) maze[nx][ny].walls[(d + 2) % 4] = true;
    };
    if (API::wallFront()) setW(x, y, f);
    if (API::wallRight()) setW(x, y, r);
    if (API::wallLeft())  setW(x, y, l);
}

void moveToNext(pair<int, int>& currentPos, pair<int, int> next) {
    Orientation nextDir;
    if (next.second > currentPos.second) nextDir = NORTH;
    else if (next.first > currentPos.first) nextDir = EAST;
    else if (next.second < currentPos.second) nextDir = SOUTH;
    else nextDir = WEST;

    turnToFace(nextDir);
    API::moveForward();
    currentPos = next;
    API::setText(currentPos.first, currentPos.second, ".");
}

int main() {
    pair<int, int> pos = {0, 0};
    
    // --- PHASE 1: To Goal ---
    while (!isGoal(pos.first, pos.second)) {
        updateWalls(pos.first, pos.second);
        bfs(pos, true);
        
        // Find closest goal cell that we actually found a path to
        pair<int, int> bestGoal = {-1, -1};
        int minDist = 1000;
        for(int i=7; i<=8; i++) for(int j=7; j<=8; j++) {
            if(maze[i][j].dist < minDist) { minDist = maze[i][j].dist; bestGoal = {i,j}; }
        }

        vector<pair<int, int>> path = getPath(pos, bestGoal);
        if (path.size() > 1) moveToNext(pos, path[1]);
    }

    // --- PHASE 2: Back to Home ---
    while (pos.first != 0 || pos.second != 0) {
        updateWalls(pos.first, pos.second);
        bfs(pos, false); // false = searching for (0,0)
        vector<pair<int, int>> path = getPath(pos, {0, 0});
        if (path.size() > 1) moveToNext(pos, path[1]);
    }

    // --- PHASE 3: Fast Run ---
    // Recalculate full path with all known walls from (0,0) to goal
    bfs({0,0}, true);
    pair<int, int> bestGoal = {-1, -1};
    int minDist = 1000;
    for(int i=7; i<=8; i++) for(int j=7; j<=8; j++) {
        if(maze[i][j].dist < minDist) { minDist = maze[i][j].dist; bestGoal = {i,j}; }
    }
    
    vector<pair<int, int>> fastPath = getPath({0, 0}, bestGoal);
    for (size_t i = 1; i < fastPath.size(); ++i) {
        moveToNext(pos, fastPath[i]);
    }

    return 0;
}