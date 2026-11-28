/* FLOODFILL ALGORITHM
-Carries out three runs, the first being for to find the goal, the second being to return to home on an unvisited route and the third to take the shortest discovered path back to base. 
-In actualization, there'd be more runs for maze mapping, like two or three (maybe two, we only have seven minutes, depends on how fast the bot is, how fast it takes to charge the batteries, how long the batteries last) 
-floodfill or unweighted dijkrsta for phase 1, and phase 2 use weighted dijkrsta
-The the final run initialized by the push of a button; we need to modularize the code
-Im not extremely sure how every line works, but it works
*/
//248.1
//-has turn penalty to prefer straighter paths when distances are equal; this is important for the speed run, where we want to minimize turns as much as possible
//apply a turn penalty after the map is built (as a tie-breaker)

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
//1:293.8 2:102.1 3:244.5 4:225.6 5:383.2
//SIMULATOR COMMS-- replaced by sensor class/sruct that reads the ir values and  motor movement functions
class API {
public:
//whether or not wall is detected front, right and left -- normally sensor data
    static bool wallFront() { cout << "wallFront" << endl; string res; cin >> res; return res == "true"; }
    static bool wallRight() { cout << "wallRight" << endl; string res; cin >> res; return res == "true"; }
    static bool wallLeft() { cout << "wallLeft" << endl; string res; cin >> res; return res == "true"; }
//movement functions
    static void moveForward() { cout << "moveForward" << endl; string res; cin >> res; }
    static void turnRight() { cout << "turnRight" << endl; string res; cin >> res; }
    static void turnLeft() { cout << "turnLeft" << endl; string res; cin >> res; }
//Display of numbers on the maze and visibility of numbers on the maze
    static void setText(int x, int y, string text) { cout << "setText " << x << " " << y << " " << text << endl; }//for number display on the simulator 
    static void setWall(int x, int y, char direction) { cout << "setWall " << x << " " << y << " " << direction << endl; }//visually draw wall at cell x,y in a specific direction
//api log to enable tracking of steps
    static void log(string text) { cout << "log " << text << endl; }
};


//GLOBAL VARIABLES
const int SIZE = 16;
int dist[SIZE][SIZE];//stores calculated single source shortest distance to the goal for each cell; e.g dist[0][0] = 14 (My current square); dist[0][1] = 13 (The square to the North); dist[1][0] = 15 (The square to the East)
bool walls[SIZE][SIZE][4]; // 0: N, 1: E, 2: S, 3: W; 3d boolean array to track presence of walls in each direction for each cell
bool visited[SIZE][SIZE];
int curX = 0, curY = 0, curDir = 0; //starting coordinated to 0,0 and facing north (0)
int dx[] = {0, 1, 0, -1}; // N, E, S, W; dx and dy are direction vectors to calculate neighboring cell coordinates based on current direction; for north, x change is 0 and y change is 1, for east x change is 1 and y change is 0, etc.
int dy[] = {1, 0, -1, 0}; //to be added or subtracted for nx and ny directions
enum Phase{SEARCH_GOAL, SEARCH_START, FAST_RUN, DONE};//enums to track the current state of the robot- they'd probably be modularized, not one file, but interconnected, since we need the maze and stats to be stored somewhere


//FLOODFILL ALGORITHM - modified to accept dynamic targets to allow for both search and speed runs
void floodFill(const vector<pair<int, int>>& targets, Phase phase) {
    //calculates how far each cell is from the target
    for (int i = 0; i < SIZE; i++)
    //loops through each cell and sets the initial distance to a large number (255) to represent unvisited cells
        for (int j = 0; j < SIZE; j++) dist[i][j] = 255;
    //queue q holding x and y corrdinate pairs to process layer by layer
    queue<pair<int, int>> q;
    //center goal consisting of these 4 coordinates
    for (auto g : targets) {
        //loops through each of the four goal coordinates, and sets the distance of those goal cells to zero; so inxdexing of a for loop with auto is first and seond, not 0 and 1; and adds goal coordinates like (7,8) to the queue 
        dist[g.first][g.second] = 0;
        q.push(g);
    }

    while (!q.empty()) {
        //runs as long as the queue has cells; Gets the first coordinate pair from the front of the queue and names it curr, then removes it from the queue
        pair<int, int> curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            //loops 4 times for each direction, and checks internal walls
            if (!walls[curr.first][curr.second][i]) {
                //Calculates the coordinates of the neighboring cell in direction i by adding the dx and dy vectors. (nx and ny stand for next X and next Y)
                int nx = curr.first + dx[i];
                int ny = curr.second + dy[i];
                //Checks if the neighboring cell is within the bounds of the maze and has not been visited yet (distance is still 255). If valid, it updates the distance of that neighboring cell to be one more than the current cell's distance, and adds it to the queue
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && dist[nx][ny] == 255) {
                    if (phase == FAST_RUN && !visited[nx][ny]) {
                        continue; // Skip this unvisited path
                    }
                    dist[nx][ny] = dist[curr.first][curr.second] + 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    for (int i = 0; i < SIZE; i++)
    //loops through entire grid one more time and kdraws the calculated distance number on every cell on the simulator
        for (int j = 0; j < SIZE; j++) API::setText(i, j, to_string(dist[i][j]));
}

void updateWalls() {
    //setsinglewall is a lambda fxn that takes x,y and direction 
    auto setSingleWall = [](int x, int y, int d) {
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
            // Mark the wall as present in the specified direction for the current cell
            walls[x][y][d] = true;
            //visually draw wall at cell x,y in a specific direction
            API::setWall(x, y, "nesw"[d]);//"nesw"[d] is a clever trick: if d is 0, it picks 'n' (north); if 1, it picks 'e', etc.
            // Update the neighbor cell's wall too
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                walls[nx][ny][(d + 2) % 4] = true;
            }
        }
    };
    //wall query;takes coordinates changing direction based on whether it's front, right, or left; and marking walls accordingly
    if (API::wallFront()) setSingleWall(curX, curY, curDir);
    if (API::wallRight()) setSingleWall(curX, curY, (curDir + 1) % 4);
    if (API::wallLeft())  setSingleWall(curX, curY, (curDir + 3) % 4);
}


int main(){
    API::log("run_start...");
    visited[curX][curY] = true;
    //infinite loop that continues until the robot reaches the goal; in each iteration, it updates the wall to remember disovered walls, runs flood fill to calculate distances, and then decides which direction to move based on the lowest distance cell adjacent to the current position
    vector <pair<int, int>> centerGoals = {{7, 7}, {7, 8}, {8, 7}, {8, 8}};
    vector<pair<int, int>> startGoal = {{0, 0}};
    Phase currentPhase = SEARCH_GOAL;
    while (true) {
        //turn off sensors for fast run
        if (currentPhase !=FAST_RUN){
            updateWalls();
        }
        vector<pair<int, int>> currentTargets = (currentPhase == SEARCH_START) ? startGoal : centerGoals;
        floodFill(currentTargets, currentPhase);

        //if the distance of the current cell is zero, it means we are at the goal, so we can go back
        if (dist[curX][curY] == 0){
            if (currentPhase == SEARCH_GOAL){
                API::log("goal_reach!_switching_to_search_start");
                for(int i=0; i<5; i++) { API::log("..."); }
                currentPhase = SEARCH_START;
                continue;
            }else if(currentPhase == SEARCH_START){
                API::log("AtStart");
                //delay
                for(int i=0; i<5; i++) { API::log("..."); }
                currentPhase = FAST_RUN;
                continue;
            }else if(currentPhase == FAST_RUN){
                API::log("speed_run_complete");
                break;
            }
        }
            //pathfindint
            //-ve one for none direction valid yet
            int bestDir = -1;
            int minDist = 255;
            int leastTurnsCost = 1000;//turn penalty
            for (int i = 0; i < 4; i++) {
            //through all four directions, chekcs if there is wall, then calculates the coordinates of the neighboring cell in that direction, 
            if (!walls[curX][curY][i]) {
                int nx = curX + dx[i];
                int ny = curY + dy[i];
                //if neighbour had lower dist than the current min-dist, min dist is updated to the main number
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                    int cellDist = dist[nx][ny];
                    if (cellDist < dist[curX][curY]) {
                        int turnCost = (i == curDir) ? 0 : 1;
                        // If it's a shorter distance, OR same distance but fewer turns -> Pick it
                        if (cellDist < minDist || (cellDist == minDist && turnCost < leastTurnsCost)) {
                            minDist = cellDist;
                            leastTurnsCost = turnCost;
                            bestDir = i;//no walls in direction i
                        }
                    }
                }
                }
            }
        
        if (bestDir != -1) {
            //if a valid direction is found, takes the desired direction, subtracts the current direction, adds 4 (to avoid negative numbers), and applies modulo 4.
            int turn = (bestDir - curDir + 4) % 4;
            //api commands
            if (turn == 1) { API::turnRight(); }
            else if (turn == 2) { API::turnRight(); API::turnRight(); }
            else if (turn == 3) { API::turnLeft(); }
            //updates internal memory which way robot facing, then move forward
            curDir = bestDir;
            API::moveForward();
            curX += dx[curDir];
            curY += dy[curDir];
            visited[curX][curY] = true;
        }
        else {
            if(dist[curX][curY]==0){
                continue; // Already at the goal, no need to turn;
            }else{
                API::log("STUCK_Turning_Around");
                // If the robot is stuck, it usually means its distance map is broken.
                // Force a 180-turn to try and find a way back to known territory.
                API::turnRight();
                API::turnRight();
                curDir = (curDir + 2) % 4;
                // Don't moveForward, just let the loop restart and re-floodfill
                
            }
        }
    }
    return 0;
}