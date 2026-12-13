/*
 * processing.c
 *
 *  Created on: Nov 5, 2026
 *      Author: thait
 */

#include "processing.h"
#include "input_reading.h"
#include "led.h"
#include "software_timer.h"
// =======================
// ======= VARIABLES =====
// =======================
void disableAllLeds(){
	HAL_GPIO_WritePin(ledred_GPIO_Port, ledred_Pin, SET);
	HAL_GPIO_WritePin(ledyellow_GPIO_Port, ledyellow_Pin, SET);
	HAL_GPIO_WritePin(ledgreen_GPIO_Port, ledgreen_Pin, SET);
	HAL_GPIO_WritePin(ledred1_GPIO_Port, ledred1_Pin, SET);
	HAL_GPIO_WritePin(ledyellow1_GPIO_Port, ledyellow1_Pin, SET);
	HAL_GPIO_WritePin(ledgreen1_GPIO_Port, ledgreen1_Pin, SET);
}


int timeRed = 5;
int timeAmber = 2;
int timeGreen = 3;
int timeRedBuffer = 5;
int timeAmberBuffer = 2;
int timeGreenBuffer = 3;


enum {
	LEDREDX_LEDGREENY,
	LEDREDX_LEDAMBERY,
	LEDREDY_LEDGREENX,
	LEDREDY_LEDAMBERX
} statusNormalMode = LEDREDX_LEDGREENY;


void INIT_MODE(){
	statusNormalMode = LEDREDX_LEDGREENY;
	setTimerNormalModeX(timeRed);
	setTimerNormalModeY(timeGreen);
	disableAllLeds();
	setTimer(1000); // trc 1 giay de bat flag
	setTimerBlink(250);
	setTimerStatus(500);
}

// Normal Mode (mode 1)
void normalMode() {

    if (timer_flag == 1) {

        timer_flag = 0;


        if (mode == 1) {

            if (timer_normal_modeX > 0) timer_normal_modeX--;
            if (timer_normal_modeY > 0) timer_normal_modeY--;


            if (timer_normal_modeX <= 0) {
                timer_normal_mode_flagX = 1;
            }
            if (timer_normal_modeY <= 0) {
                timer_normal_mode_flagY = 1;
            }
        }


        setTimer(1000);
    }


    switch (statusNormalMode) {


        case LEDREDX_LEDGREENY:

            HAL_GPIO_WritePin(ledred_GPIO_Port, ledred_Pin, RESET);
            HAL_GPIO_WritePin(ledgreen1_GPIO_Port, ledgreen1_Pin, RESET);


            if (timer_normal_mode_flagY == 1) {
                statusNormalMode = LEDREDX_LEDAMBERY;
                disableAllLeds();
                setTimerNormalModeY(timeAmber);

                timer_normal_mode_flagY = 0;
                break;
            }

            break;


        case LEDREDX_LEDAMBERY:

            HAL_GPIO_WritePin(ledred_GPIO_Port, ledred_Pin, RESET);
            HAL_GPIO_WritePin(ledyellow1_GPIO_Port, ledyellow1_Pin, RESET);


            if (timer_normal_mode_flagY == 1) {
                statusNormalMode = LEDREDY_LEDGREENX;
                disableAllLeds();
                setTimerNormalModeX(timeGreen);
                setTimerNormalModeY(timeRed);


                timer_normal_mode_flagY = 0;
                break;
            }

            break;

        case LEDREDY_LEDGREENX:

            HAL_GPIO_WritePin(ledgreen_GPIO_Port, ledgreen_Pin, RESET);
            HAL_GPIO_WritePin(ledred1_GPIO_Port, ledred1_Pin, RESET);


            if (timer_normal_mode_flagX == 1) {
                statusNormalMode = LEDREDY_LEDAMBERX;
                disableAllLeds();
                setTimerNormalModeX(timeAmber);

                timer_normal_mode_flagX = 0;
                break;
            }

            break;


        case LEDREDY_LEDAMBERX:

            HAL_GPIO_WritePin(ledyellow_GPIO_Port, ledyellow_Pin, RESET);
            HAL_GPIO_WritePin(ledred1_GPIO_Port, ledred1_Pin, RESET);

            if (timer_normal_mode_flagX == 1) {
                statusNormalMode = LEDREDX_LEDGREENY;
                disableAllLeds();
                setTimerNormalModeX(timeRed);
                setTimerNormalModeY(timeGreen);

                timer_normal_mode_flagX = 0;
                break;
            }

            break;

        default:
            break;
    }
}
// change time red mode (mode 2)
void changeTimeRedMode(){
	if (timer_blink_flag == 1) {
		HAL_GPIO_TogglePin(ledred_GPIO_Port, ledred_Pin);
		HAL_GPIO_TogglePin(ledred1_GPIO_Port,ledred1_Pin);


		setTimerBlink(250);
	}
	displayrow(2);
	displaycol(timeRedBuffer);
}
// change time amber mode (mode 3)
void changeTimeAmberMode(){
	if (timer_blink_flag == 1) {
		HAL_GPIO_TogglePin(ledyellow_GPIO_Port, ledyellow_Pin);
		HAL_GPIO_TogglePin(ledyellow1_GPIO_Port, ledyellow1_Pin);
		setTimerBlink(250);
	}
	displayrow(3);
	displaycol(timeAmberBuffer);
}
// change time green mode (mode 4)
void changeTimeGreenMode(){
	if (timer_blink_flag == 1) {
		HAL_GPIO_TogglePin(ledgreen_GPIO_Port, ledgreen_Pin);
		HAL_GPIO_TogglePin(ledgreen1_GPIO_Port, ledgreen1_Pin);
		setTimerBlink(250);
	}
	displayrow(4);
	displaycol(timeGreenBuffer);
}

// fsm
void fsm(){
	switch(mode){
	case 1:
		normalMode();
		displayrow(timer_normal_modeX);
		displaycol(timer_normal_modeY);
		break;
	case 2:
		changeTimeRedMode();
		break;
	case 3:
		changeTimeAmberMode();
		break;
	case 4:
		changeTimeGreenMode();
		break;
	default:
		mode = 1;
		break;
	}
}
