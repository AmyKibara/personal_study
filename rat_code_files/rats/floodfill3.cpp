#include <iostream>
#include <string>
#include <vector>
#include <queue>
//251.9
using namespace std;

// --- MMS API ---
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
    static void setColor(int x, int y, char color) { cout << "setColor " << x << " " << y << " " << color << endl; }
};

const int SIZE = 16;
int dist[SIZE][SIZE];
bool walls[SIZE][SIZE][4]; 
int curX = 0, curY = 0, curDir = 0; 
int dx[] = {0, 1, 0, -1}; // 0:N, 1:E, 2:S, 3:W
int dy[] = {1, 0, -1, 0}; 

void floodFill(vector<pair<int, int>> goals) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) dist[i][j] = 255;

    queue<pair<int, int>> q;
    for (auto g : goals) {
        dist[g.first][g.second] = 0;
        q.push(g);
    }

    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();
        for (int i = 0; i < 4; i++) {
            if (!walls[curr.first][curr.second][i]) {
                int nx = curr.first + dx[i];
                int ny = curr.second + dy[i];
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && dist[nx][ny] == 255) {
                    dist[nx][ny] = dist[curr.first][curr.second] + 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    // Optional: Visual update for MMS
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) API::setText(i, j, to_string(dist[i][j]));
}

void updateWalls() {
    auto setSingleWall = [](int x, int y, int d) {
        walls[x][y][d] = true;
        API::setWall(x, y, "nesw"[d]);
        int nx = x + dx[d], ny = y + dy[d];
        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) walls[nx][ny][(d + 2) % 4] = true;
    };
    if (API::wallFront()) setSingleWall(curX, curY, curDir);
    if (API::wallRight()) setSingleWall(curX, curY, (curDir + 1) % 4);
    if (API::wallLeft())  setSingleWall(curX, curY, (curDir + 3) % 4);
}

void turnAndMove(int bestDir) {
    int turn = (bestDir - curDir + 4) % 4;
    if (turn == 1) API::turnRight();
    else if (turn == 2) { API::turnRight(); API::turnRight(); }
    else if (turn == 3) API::turnLeft();
    
    curDir = bestDir;
    API::moveForward();
    curX += dx[curDir];
    curY += dy[curDir];
}

// Logic to find the next best neighbor cell
int getBestDir() {
    int bestDir = -1, minDist = 255;
    for (int i = 0; i < 4; i++) {
        if (!walls[curX][curY][i]) {
            int nx = curX + dx[i], ny = curY + dy[i];
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && dist[nx][ny] < minDist) {
                minDist = dist[nx][ny];
                bestDir = i;
            }
        }
    }
    return bestDir;
}

int main() {
    vector<pair<int, int>> center = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> start = {{0, 0}};

    // 1. SEARCH RUN (To Center)
    while (true) {
        updateWalls();
        floodFill(center);
        if (dist[curX][curY] == 0) break; 
        turnAndMove(getBestDir());
    }

    // 2. RETURN RUN (Back to Start)
    // We do this so the robot is physically at (0,0) for the speed run
    while (true) {
        updateWalls();
        floodFill(start);
        if (dist[curX][curY] == 0) break;
        turnAndMove(getBestDir());
    }

    // 3. SPEED RUN (Back to Center)
    // No wall updates here, just pure speed logic
    while (true) {
        floodFill(center); 
        if (dist[curX][curY] == 0) break;
        API::setColor(curX, curY, 'g'); // Highlight path in Green
        turnAndMove(getBestDir());
    }

    return 0;
}