#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;
//unweighted maybe, to goal only 489.5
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
const int INF = 1e8;
enum Orientation { NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3 };

struct State {
    int x, y;
    Orientation dir;
    int cost;
    bool operator>(const State& other) const { return cost > other.cost; }
};

bool walls[N][N][4]; 
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

void updateWalls(int x, int y, Orientation facing) {
    auto setWall = [&](int cx, int cy, int dir) {
        walls[cx][cy][dir] = true;
        int nx = cx + dx[dir], ny = cy + dy[dir];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) walls[nx][ny][(dir + 2) % 4] = true;
    };
    if (API::wallFront()) setWall(x, y, facing);
    if (API::wallRight()) setWall(x, y, (facing + 1) % 4);
    if (API::wallLeft())  setWall(x, y, (facing + 3) % 4);
}

vector<string> planFastestPath(int startX, int startY, Orientation startDir) {
    int dist[N][N][4];
    pair<State, string> parent[N][N][4]; 
    for(int i=0; i<N; i++) for(int j=0; j<N; j++) for(int d=0; d<4; d++) dist[i][j][d] = INF;

    priority_queue<State, vector<State>, greater<State>> pq;
    dist[startX][startY][startDir] = 0;
    pq.push({startX, startY, startDir, 0});

    State goalState = {-1, -1, NORTH, INF};
    while(!pq.empty()) {
        State curr = pq.top(); pq.pop();
        if(curr.cost > dist[curr.x][curr.y][curr.dir]) continue;
        if((curr.x == 7 || curr.x == 8) && (curr.y == 7 || curr.y == 8)) { goalState = curr; break; }

        if(!walls[curr.x][curr.y][curr.dir]) {
            int nx = curr.x + dx[curr.dir], ny = curr.y + dy[curr.dir];
            if(nx >= 0 && nx < N && ny >= 0 && ny < N) {
                if(dist[nx][ny][curr.dir] > curr.cost + 10) {
                    dist[nx][ny][curr.dir] = curr.cost + 10;
                    parent[nx][ny][curr.dir] = {curr, "moveForward"};
                    pq.push({nx, ny, curr.dir, dist[nx][ny][curr.dir]});
                }
            }
        }
        Orientation nR = (Orientation)((curr.dir + 1) % 4), nL = (Orientation)((curr.dir + 3) % 4);
        if(dist[curr.x][curr.y][nR] > curr.cost + 25) {
            dist[curr.x][curr.y][nR] = curr.cost + 25;
            parent[curr.x][curr.y][nR] = {curr, "turnRight"};
            pq.push({curr.x, curr.y, nR, dist[curr.x][curr.y][nR]});
        }
        if(dist[curr.x][curr.y][nL] > curr.cost + 25) {
            dist[curr.x][curr.y][nL] = curr.cost + 25;
            parent[curr.x][curr.y][nL] = {curr, "turnLeft"};
            pq.push({curr.x, curr.y, nL, dist[curr.x][curr.y][nL]});
        }
    }
    vector<string> cmds;
    if(goalState.x == -1) return cmds;
    State t = goalState;
    while(!(t.x == startX && t.y == startY && t.dir == startDir)) {
        auto p = parent[t.x][t.y][t.dir];
        cmds.push_back(p.second); t = p.first;
    }
    reverse(cmds.begin(), cmds.end());
    return cmds;
}

int main() {
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            for(int d=0; d<4; d++) walls[i][j][d] = false;
            if (i == 0) walls[i][j][WEST] = true;
            if (i == N-1) walls[i][j][EAST] = true;
            if (j == 0) walls[i][j][SOUTH] = true;
            if (j == N-1) walls[i][j][NORTH] = true;
        }
    }
    int curX = 0, curY = 0; Orientation facing = NORTH;
    while (true) {
        if ((curX == 7 || curX == 8) && (curY == 7 || curY == 8)) break;
        updateWalls(curX, curY, facing);
        vector<string> path = planFastestPath(curX, curY, facing);
        if (path.empty()) break;
        string move = path[0];
        if (move == "moveForward") { API::moveForward(); curX += dx[facing]; curY += dy[facing]; }
        else if (move == "turnRight") { API::turnRight(); facing = (Orientation)((facing+1)%4); }
        else if (move == "turnLeft") { API::turnLeft(); facing = (Orientation)((facing+3)%4); }
        API::setColor(curX, curY, 'G');
    }
    return 0;
}