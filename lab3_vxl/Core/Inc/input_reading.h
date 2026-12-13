

#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include "main.h"
#define NUM_OF_BUTTONS 3
#define BUTTON_IS_PRESSED GPIO_PIN_RESET
#define BUTTON_IS_RELEASED	GPIO_PIN_SET
#define INITIAL_BUTTON_STATE BUTTON_IS_RELEASED

#define TIME_PRESS 100


extern int mode;


void getKeyInput();
void keyProcessing(int num);
void keyHoldProcessing(int num);

#endif /* INC_INPUT_READING_H_ */
