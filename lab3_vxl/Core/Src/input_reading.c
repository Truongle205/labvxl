/*
 * input_reading.c
 *
 *  Created on: Nov 4, 2026
 *      Author: thait
 */

#include "input_reading.h"
#include "processing.h"
int keyReg0[NUM_OF_BUTTONS] = {INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE};// GPIO pin set
int keyReg1[NUM_OF_BUTTONS] = {INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE};
int keyReg2[NUM_OF_BUTTONS] = {INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE};

int keyRegPast[NUM_OF_BUTTONS] = {INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE, INITIAL_BUTTON_STATE};

int timerForKeyPress[NUM_OF_BUTTONS] = {TIME_PRESS, TIME_PRESS, TIME_PRESS}; // giu 1 s moi la long press

int mode = 1;

// key processing for key press
void keyProcessing(int num) {
    switch(num) {
        // Nút 0: Chuyển Mode (Giữ nguyên)
        case 0:
            // Chuyển mode tuần hoàn 1 -> 2 -> 3 -> 4 -> 1
            mode = (mode % 4) + 1;

            // Các lệnh chung cho việc chuyển mode
            timeRedBuffer = timeRed;
            timeAmberBuffer = timeAmber;
            timeGreenBuffer = timeGreen;
            disableAllLeds();

            // Khởi tạo chỉ khi chuyển về Mode 1
            if (mode == 1) {
                INIT_MODE();
            }
            break;

        // Nút 1: Tăng Thời Gian (Dùng switch-case thay vì con trỏ)
        case 1:
            switch(mode) {
                case 2: // Chế độ chỉnh Đỏ
                    timeRedBuffer++;
                    if (timeRedBuffer > 99) {
                        timeRedBuffer = 1;
                    }
                    break;
                case 3: // Chế độ chỉnh Vàng
                    timeAmberBuffer++;
                    if (timeAmberBuffer > 99) {
                        timeAmberBuffer = 1;
                    }
                    break;
                case 4: // Chế độ chỉnh Xanh
                    timeGreenBuffer++;
                    if (timeGreenBuffer > 99) {
                        timeGreenBuffer = 1;
                    }
                    break;
                default:
                    break;
            }
            break;

        // Nút 2: Lưu Thời Gian (Dùng switch-case thay vì if/else dài)
        case 2:
            switch(mode) {
                case 2: // Chế độ chỉnh Đỏ -> Lưu Đỏ
                    timeRed = timeRedBuffer;
                    break;
                case 3: // Chế độ chỉnh Vàng -> Lưu Vàng
                    timeAmber = timeAmberBuffer;
                    break;
                case 4: // Chế độ chỉnh Xanh -> Lưu Xanh
                    timeGreen = timeGreenBuffer;
                    break;
                default:
                    break;
            }
            break;

        default:
            break;
    }
}
// long key press == key press
void keyHoldProcessing(int num){
	keyProcessing(num);
}

// get key press action for 3 button
void getKeyInput(){
	for (int i = 0; i < NUM_OF_BUTTONS; i++){
		keyReg0[i] = keyReg1[i];
		keyReg1[i] = keyReg2[i];
		if (i == 0) {
			keyReg2[i] = HAL_GPIO_ReadPin(button1_GPIO_Port, button1_Pin);
		}
		if (i == 1){
			keyReg2[i] = HAL_GPIO_ReadPin(button2_GPIO_Port, button2_Pin);
		}
		if (i == 2){
			keyReg2[i] =HAL_GPIO_ReadPin(button3_GPIO_Port, button3_Pin);
		}
		if ((keyReg0[i] == keyReg1[i]) && (keyReg1[i] == keyReg2[i])) { // stable input
			if (keyRegPast[i] != keyReg2[i]){ // press and release
				keyRegPast[i] = keyReg2[i]; //cap nhat trang thai moi
				if (keyReg2[i] == BUTTON_IS_PRESSED) {
					timerForKeyPress[i] = TIME_PRESS;

					keyProcessing(i);
				}
			}else { // press and hold
				timerForKeyPress[i]--;
				if (timerForKeyPress[i] <= 0){
					timerForKeyPress[i] = TIME_PRESS; // nhan qua 1 s reset lai timmer va xu ly nhan giu nhu nhan thuong

					if (keyReg2[i] == BUTTON_IS_PRESSED){
						keyHoldProcessing(i);
					}
				}
			}
		}
	}
}
