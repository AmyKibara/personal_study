#include "GlobalMaze.h"
#include "HardwareAPI.h"
#include "MazeBrain.h"
#include "main.h"


void runLHR(bool returnHome);
void runModifiedFloodfill(bool returnHome);
void runPCA(bool returnHome);
void runWeightedDijkstra(bool returnHome);
void runWyardMeng(bool returnHome);
void downloadMazeData();


// --- Helper Function: Wait for a specific button safely ---
void waitForButton(uint16_t buttonPin) {
    /* API::log("Waiting for button press...");
    
    // 1. Wait until the button is PRESSED
    // (Assuming active-low: Pin is RESET when pressed, SET when resting)
    while(HAL_GPIO_ReadPin(GPIOB, buttonPin) == GPIO_PIN_SET) {
        // Blink LED_MOVE (PB10) rapidly to show we are waiting for input
        HAL_GPIO_TogglePin(GPIOB, LED_MOVE_Pin);
        HAL_Delay(100); 
    }
    
    // Turn LED_MOVE solid so you know the press registered
    HAL_GPIO_WritePin(GPIOB, LED_MOVE_Pin, GPIO_PIN_SET); 
    
    // 2. Debounce delay
    HAL_Delay(50); 
    
    // 3. Wait until the button is RELEASED
    while(HAL_GPIO_ReadPin(GPIOB, buttonPin) == GPIO_PIN_RESET) {
        // Do nothing, just wait for finger to lift off
    }

    // Turn LED_MOVE off
    HAL_GPIO_WritePin(GPIOB, LED_MOVE_Pin, GPIO_PIN_RESET);
    
    // 4. Give you 1 second to move your hand out of the maze!
    HAL_Delay(1000);  */
}

// --- Main Strategy Function ---
extern "C" void run_micromouse_strategy(void) {
    /* // Small delay at startup so motors don't instantly jerk on power-up
    HAL_Delay(1000); 
    
    // ==========================================
    // 1. POWER ON: Auto Calibration / LHR
    // ==========================================
    API::log("State: Auto LHR / Calibration");
    runLHR(false); // Does initial movements, measures distances, etc.
    API::log("Calibration Complete.");


    // ==========================================
    // 2. FIRST PRESS (Button A): Floodfill
    // ==========================================
    waitForButton(BTN_MODE_Pin); // Wait for Button A
    API::log("State: Floodfill Search");
    runModifiedFloodfill(true); // Goes to center and back home
    API::log("Floodfill Complete.");


    // ==========================================
    // 3. SECOND PRESS (Button A): PCA
    // ==========================================
    waitForButton(BTN_MODE_Pin); // Wait for Button A
    API::log("State: PCA Exploration");
    runPCA(true); 
    API::log("PCA Complete.");


    // ==========================================
    // 4. THIRD PRESS (Button A): Dijkstra
    // ==========================================
    waitForButton(BTN_MODE_Pin); // Wait for Button A
    API::log("State: Dijkstra Speed Run");
    runWeightedDijkstra(true);
    API::log("Dijkstra Complete.");


    // ==========================================
    // 5. FOURTH PRESS (Button B): Final Run
    // ==========================================
    // Notice we changed the pin to BTN_START_Pin (Button B)
    waitForButton(BTN_START_Pin); 
    API::log("State: Final Run (Wyard Meng)");
    runWyardMeng(false); 
    API::log("Final Run Complete.");


    // ==========================================
    // 6. FIFTH PRESS (Button B): Download Data
    // ==========================================
    waitForButton(BTN_START_Pin); // Wait for Button B
    API::log("Downloading Maze Data...");
    downloadMazeData();


    // ==========================================
    // 7. DONE: Victory Dance
    // ==========================================
    API::log("All routines complete!");
    while(1) {
        // Slow blink to indicate totally finished
        HAL_GPIO_TogglePin(GPIOB, LED_MOVE_Pin);
        HAL_Delay(500);
    } */
}


// Volatile flag so the compiler knows it changes inside an interrupt!
volatile bool button_pressed = false;

// --- The STM32 Hardware Interrupt Callback ---
extern "C" void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    /* if (GPIO_Pin == BTN_MODE_Pin) { // Check if it was PB14
        // To prevent triggers when releasing the button, 
        // we only set the flag if the button is currently PRESSED (Low).
        if (HAL_GPIO_ReadPin(GPIOB, BTN_MODE_Pin) == GPIO_PIN_RESET) {
            button_pressed = true;
        }
    } */
}

// --- Helper: Wait for Interrupt ---
void waitForButtonEXTI() {
    /* API::log("Waiting for EXTI Button Press...");
    button_pressed = false; // Clear any accidental old presses
    
    // Wait until the interrupt sets the flag to true
    while (!button_pressed) {
        // You can blink your PB10 LED here to show it's waiting
        HAL_GPIO_TogglePin(GPIOB, LED_MOVE_Pin);
        HAL_Delay(100);
    }
    
    // Turn off waiting LED, clear flag, and wait 1 sec to remove hand
    HAL_GPIO_WritePin(GPIOB, LED_MOVE_Pin, GPIO_PIN_RESET);
    button_pressed = false; 
    HAL_Delay(1000);  */
}

// --- Main Tuning Strategy ---
extern "C" void run_micromouse_strategy(void) {
    /* HAL_Delay(1000); // Startup settle

    API::log("--- PID TUNING MODE ---");

    while(1) {
        // 1. Turn OFF the "Complete" LED (PB12)
        HAL_GPIO_WritePin(GPIOB, LED_WALL_Pin, GPIO_PIN_RESET);

        // 2. Wait for you to press PB14
        waitForButtonEXTI();

        // 3. Run the movements
        API::log("Testing PID: Move Forward");
        API::moveForward();
        
        HAL_Delay(500); // Small pause between movements
        
        API::log("Testing PID: Turn Right");
        API::turnRight();

        // 4. DONE! Turn ON the "Complete" LED (PB12)
        API::log("Sequence Complete. LED ON.");
        HAL_GPIO_WritePin(GPIOB, LED_WALL_Pin, GPIO_PIN_SET);
        
        // Loop goes back to the top and waits for the next button press!
    } */
}