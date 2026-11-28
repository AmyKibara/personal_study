#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <stack>
#include <string>
#include <algorithm>
#include <utility>
//to goal only, 469.7 unweighted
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
    static void setWall(int x, int y, char direction) { cout << "setWall " << x << " " << y << " " << direction << endl; }
};

const int N = 16;
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct Cell {
    int x, y;
    int dist;
    pair<int, int> parent;
    bool visited;
    bool walls[4]; // 0:N, 1:E, 2:S, 3:W

    Cell() : dist(numeric_limits<int>::max()), parent({-1, -1}), visited(false) {
        for (int i = 0; i < 4; i++) walls[i] = false;
    }
};

Cell maze[N][N];
Orientation facing = NORTH;

// COORDINATE SYSTEM: Standard Cartesian (X is East/West, Y is North/South)
int dx[4] = {0, 1, 0, -1}; // N, E, S, W
int dy[4] = {1, 0, -1, 0}; // N, E, S, W

struct CompareDist {
    bool operator()(Cell* a, Cell* b) { return a->dist > b->dist; }
};

void dijkstra(pair<int, int> start, pair<int, int> goal) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].dist = numeric_limits<int>::max();
            maze[i][j].visited = false;
        }
    }

    maze[start.first][start.second].dist = 0;
    priority_queue<Cell*, vector<Cell*>, CompareDist> pq;
    pq.push(&maze[start.first][start.second]);

    while (!pq.empty()) {
        Cell* u = pq.top();
        pq.pop();

        if (u->visited) continue;
        u->visited = true;

        if (u->x == goal.first && u->y == goal.second) break;

        for (int dir = 0; dir < 4; dir++) {
            if (u->walls[dir]) continue;

            int nx = u->x + dx[dir];
            int ny = u->y + dy[dir];

            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                Cell* v = &maze[nx][ny];
                if (u->dist + 1 < v->dist) {
                    v->dist = u->dist + 1;
                    v->parent = {u->x, u->y};
                    pq.push(v);
                }
            }
        }
    }
}

vector<pair<int, int>> reconstructPath(pair<int, int> start, pair<int, int> goal) {
    vector<pair<int, int>> path;
    if (maze[goal.first][goal.second].dist == numeric_limits<int>::max()) return path;

    pair<int, int> cur = goal;
    while (cur != start && cur.first != -1) {
        path.push_back(cur);
        cur = maze[cur.first][cur.second].parent;
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

void turnToFace(Orientation targetDir) {
    while (facing != targetDir) {
        int diff = (targetDir - facing + 4) % 4;
        if (diff == 1) {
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
    int absLeft = (facing + 3) % 4;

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
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
        }
    }

    pair<int, int> currentPos = {0, 0};
    pair<int, int> goal = {7, 7}; // MMS Center is usually (7,7), (7,8), (8,7), or (8,8)

    while (currentPos != goal) {
        updateWalls(currentPos.first, currentPos.second);
        dijkstra(currentPos, goal);
        
        vector<pair<int, int>> path = reconstructPath(currentPos, goal);
        if (path.size() < 2) {
            cerr << "No path found!" << endl;
            break;
        }

        pair<int, int> next = path[1];
        Orientation nextDir;
        if (next.second > currentPos.second) nextDir = NORTH;
        else if (next.first > currentPos.first) nextDir = EAST;
        else if (next.second < currentPos.second) nextDir = SOUTH;
        else nextDir = WEST;

        turnToFace(nextDir);
        API::moveForward();
        currentPos = next;
        
        API::setText(currentPos.first, currentPos.second, to_string(maze[currentPos.first][currentPos.second].dist));
    }

    cerr << "Goal reached!" << endl;
    return 0;
}