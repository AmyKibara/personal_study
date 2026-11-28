#include "strategy.h"
#include "main.h"
#include "irs.h" 
#include "encoders.h"
#include <stdio.h>

// External algorithm references
extern void runModifiedFloodfill(bool returnHome);
extern void runPCA(bool returnHome);
extern void runAStar(bool returnHome);
extern void runWyardMeng();
extern void printMazeWalls();
extern void printMazeExplored();
extern "C" {
    void resetMotors();
    uint16_t leftWallRef, rightWallRef, frontLeftRef, frontRightRef;
    uint16_t currentL, currentR, currentFL, currentFR;
}


MouseState currentState = STATE_IDLE;
MouseState nextState = STATE_CALIBRATE;

void handle_button() {
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET) { // Button Down
        uint32_t pressTime = HAL_GetTick();
        while(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET){
            HAL_Delay(10); // Debounce delay
        }; // Wait for release
        
        uint32_t duration = HAL_GetTick() - pressTime;
        
        if (duration > 2000) { 
            // LONG PRESS: Jump straight to Speed Run if map exists
            currentState = STATE_SPEED_RUN;
        } else {
            // SHORT PRESS: Advance state
            currentState = nextState;
            // Cycle through states
            switch (currentState) {
                case STATE_CALIBRATE:
                    nextState = STATE_SEARCH_FLOODFILL;
                    break;
                case STATE_SEARCH_FLOODFILL:
                    nextState = STATE_SEARCH_PCA;
                    break;
                case STATE_SEARCH_PCA:
                    nextState = STATE_SEARCH_A_STAR;
                    break;
                case STATE_SEARCH_A_STAR:
                    nextState = STATE_DOWNLOAD_DATA;
                    break;
                case STATE_DOWNLOAD_DATA:
                    nextState = STATE_CALIBRATE; // Loop back to start
                    break;
                default:
                    nextState = STATE_CALIBRATE;
                    break;
            }
        }
    }
}

void strategy_main() {
    while (1) {
        handle_button();

        switch (currentState) {
            case STATE_IDLE:
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
                resetMotors();
                break;

            case STATE_CALIBRATE:

                currentL  = readIR(IR_LEFT);
                currentR = readIR(IR_RIGHT);
                currentFL = readIR(IR_FRONT_LEFT);
                currentFR = readIR(IR_FRONT_RIGHT);
                if (currentL > WALL_THRESHOLD) leftWallRef = currentL;
                if (currentR > WALL_THRESHOLD) rightWallRef = currentR;
                if (currentFL > WALL_THRESHOLD) frontLeftRef = currentFL;
                if (currentFR > WALL_THRESHOLD) frontRightRef = currentFR;

                for(int i=0; i<5; i++){
                    HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                    HAL_Delay(150);
                    HAL_GPIO_TogglePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin);
                    HAL_Delay(150);
                }
                currentState = STATE_IDLE; // Park the rat until the next button press
                break;

            case STATE_SEARCH_FLOODFILL:
                runModifiedFloodfill(true); 
                currentState = STATE_IDLE; 
                break;

            case STATE_SEARCH_PCA:
                runPCA(true); 
                currentState = STATE_IDLE;
                break;

            case STATE_SEARCH_A_STAR:
                runAStar(true); 
                currentState = STATE_IDLE;
                break;

            case STATE_SPEED_RUN:
                runWyardMeng();
                currentState = STATE_IDLE;
                break;

            case STATE_DOWNLOAD_DATA:
            for(int i=0; i<3; i++) {
                HAL_GPIO_WritePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin, GPIO_PIN_SET);
                HAL_Delay(50);
                HAL_GPIO_WritePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin, GPIO_PIN_RESET);
                HAL_Delay(50);
            }
                printMazeWalls();
                printMazeExplored();
                printf("\r\n--- DOWNLOAD COMPLETE ---\r\n");
                currentState = STATE_IDLE;
                break;
        }
    }
}