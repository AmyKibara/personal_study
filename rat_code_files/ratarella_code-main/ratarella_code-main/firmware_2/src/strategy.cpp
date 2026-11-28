#include "strategy.h"
#include "main.h"
#include "irs.h" 
#include "pid.h"
#include "encoders.h"
#include "controller.h"
#include <stdio.h>

extern void runModifiedFloodfill(bool returnHome);
extern void runPCA(bool returnHome);
extern void runAStar(bool returnHome);
extern void runWyardMeng();
extern void printMazeWalls();
extern void printMazeExplored();

extern "C" {
    void resetMotors();
    void move(int8_t n);
    void turn(int8_t n);
}

MouseState currentState = STATE_IDLE;
MouseState nextState = STATE_CALIBRATE;
GPIO_PinState button_idle_state;

void handle_button() {
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) != button_idle_state) {
        HAL_Delay(50);
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) != button_idle_state) {
            uint32_t press_start_time = HAL_GetTick();
            while(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) != button_idle_state);
            uint32_t duration = HAL_GetTick() - press_start_time;
            HAL_Delay(50);
            if (duration > 2000) currentState = STATE_SPEED_RUN;
            else {
                currentState = nextState;
                switch (currentState) {
                    case STATE_CALIBRATE:         nextState = STATE_SEARCH_FLOODFILL; break;
                    case STATE_SEARCH_FLOODFILL:  nextState = STATE_SEARCH_PCA;       break;
                    case STATE_SEARCH_PCA:        nextState = STATE_SEARCH_A_STAR;    break;
                    case STATE_SEARCH_A_STAR:     nextState = STATE_DOWNLOAD_DATA;    break;
                    case STATE_DOWNLOAD_DATA:     nextState = STATE_CALIBRATE;        break;
                    default:                      nextState = STATE_CALIBRATE;        break;
                }
            }
        }
    }
}

extern "C" void strategy_main() {
    button_idle_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14);
    while (1) {
        handle_button();

        switch (currentState) {
            case STATE_IDLE:
                resetMotors();
                resetPID();
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET); // Turn on LED_MOVE to indicate idle state
                break;

            case STATE_CALIBRATE: {
                const int samples = 100;
                uint32_t amb_L = 0, amb_FL = 0, amb_FR = 0, amb_R = 0;
                uint32_t wall_L = 0, wall_FL = 0, wall_FR = 0, wall_R = 0;
                //--STEP 1: AMBIENT READINGS (Emitters OFF)--
                for (int i = 0; i < samples; i++) {
                    amb_L += readIR(IR_LEFT);
                    amb_FL += readIR(IR_FRONT_LEFT);
                    amb_FR += readIR(IR_FRONT_RIGHT);
                    amb_R += readIR(IR_RIGHT);
                    HAL_Delay(5);
                }
                amb_L /= samples; amb_FL /= samples; amb_FR /= samples; amb_R /= samples;
                //I'D RATHER INCLUDE WWAITBUTTON DEBOUNCE IN THIS CALIBRATION STEP THAN RISK MISREADING IR VALUES DURING A LONG PRESS
                for(int i=0; i<5; i++) {
                    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_10);
                    HAL_Delay(300);
                }
                HAL_Delay(2000);
                //--STEP 2: ACTIVE READINGS (Emitters ON)--Blink LEDs to indicate calibration in progress--
                for (int i = 0; i < samples; i++) {
                    wall_L += readIR(IR_LEFT);
                    wall_FL += readIR(IR_FRONT_LEFT);
                    wall_FR += readIR(IR_FRONT_RIGHT);
                    wall_R += readIR(IR_RIGHT);
                    HAL_Delay(5);
                }
                wall_L /= samples; wall_FL /= samples; wall_FR /= samples; wall_R /= samples;
                
                //Calculate thresholds with some margin
                float k = 0.6f; // 60% of the way from ambient to wall signal
                thresh_L = (uint16_t)(amb_L + k * (wall_L - amb_L));
                thresh_FL = (uint16_t)(amb_FL + k * (wall_FL - amb_FL));
                thresh_FR = (uint16_t)(amb_FR + k * (wall_FR - amb_FR));
                thresh_R = (uint16_t)(amb_R + k * (wall_R - amb_R));
                thresh_F = (thresh_FL + thresh_FR) / 2;

                // --- NEW CODE: Assign values for perfect PID wall centering! ---
                leftWallRef = wall_L;
                rightWallRef = wall_R;
                frontLeftRef = wall_FL;
                frontRightRef = wall_FR;

                //Done with calibration, now we wait for the next button press to start the search algorithms
                for (int i = 0; i < 10; i++) {
                    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_10);
                    HAL_Delay(100);
                }
                currentState = STATE_IDLE;
                break;
            } 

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
                printMazeWalls();
                printMazeExplored();
                for(int i=0; i<10; i++) {
                HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_10);
                HAL_Delay(1000);
                }
                currentState = STATE_IDLE;
                break;
        }
    }
}