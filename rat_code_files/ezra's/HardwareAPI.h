/*
 * HardwareAPI.h
 * 
 * Replaces the MMS Simulator API. 
 * This class links the C++ maze logic directly to your C hardware functions.
 */

#ifndef HARDWARE_API_H
#define HARDWARE_API_H

#ifdef __cplusplus
extern "C" {
#endif

    // Include the C-based hardware control headers
    #include "irs.h"
    #include "controller.h"
    #include "motors.h"

#ifdef __cplusplus
}
#endif

// Define your sensor thresholds here! 
// You WILL need to tune these numbers based on testing your real mouse in a real maze.
#define WALL_THRESHOLD_FRONT 2000 
#define WALL_THRESHOLD_LEFT  1500
#define WALL_THRESHOLD_RIGHT 1500

class API {
public:
    // Sensor reading functions
    static bool wallFront();
    static bool wallRight();
    static bool wallLeft();
    
    // Movement functions
    static void moveForward();
    static void turnRight();
    static void turnLeft();
    static void moveMultiple(int cells) { move(cells); }
    
    // Arc turns for high-speed runs
    static void arcTurnRight() { ::arcTurnRight(); }
    static void arcTurnLeft()  { ::arcTurnLeft(); }

    // Simulator stub functions (so your algorithms don't break, but they do nothing on hardware)
    static void setText(int x, int y, const char* text);
    static void setWall(int x, int y, char dir);
    static void setColor(int x, int y, char color);

    // Now actually prints over UART!
    static void log(const char* text);
};

#endif // HARDWARE_API_H