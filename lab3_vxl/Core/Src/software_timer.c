/*
 * software_timer.c
 *
 *  Created on: Nov 4, 2026
 *      Author: thait
 */

#include "main.h"
#include "software_timer.h"
#include "led.h"

// ======================
//      CONFIGURATION
// ======================

#define TICK 10



// ======================
//       VARIABLES
// ======================
// timer cho main system (1s loop)
int timer_counter = 0;
int timer_flag = 0;

// timer cho led status
int timer_status = 0;
int timer_status_flag = 0;

// timer cho blinking led trong mode 2,3,4
int timer_blink = 0;
int timer_blink_flag = 0;

// timer cho đèn line X
int timer_normal_modeX = 0;
int timer_normal_mode_flagX = 0;

// timer cho đèn line Y
int timer_normal_modeY = 0;
int timer_normal_mode_flagY = 0;


// ======================
//      TIMER SETTERS
// ======================


void setTimer(int duration){ //ms
	timer_counter = duration / TICK;
	timer_flag = 0;
}

void setTimerStatus(int duration){
	timer_status = duration / TICK;
	timer_status_flag = 0;
}

void setTimerBlink(int duration){//ms
	timer_blink = duration / TICK;
	timer_blink_flag = 0;
}


void setTimerNormalModeX(int duration){//s
	timer_normal_modeX = duration;
	timer_normal_mode_flagX = 0;
}

void setTimerNormalModeY(int duration){
	timer_normal_modeY = duration;
	timer_normal_mode_flagY = 0;
}

void timerRunTIM2() {
	if (timer_counter > 0){
		timer_counter--;
		if (timer_counter <= 0) timer_flag = 1;
	}

	if (timer_blink > 0){
		timer_blink--;
		if (timer_blink <= 0) timer_blink_flag = 1;
	}

	if (timer_status > 0){
		timer_status--;
		if (timer_status <= 0) timer_status_flag = 1;
	}
}
