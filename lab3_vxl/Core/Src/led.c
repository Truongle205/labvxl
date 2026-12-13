/*
 * led.c
 *
 *  Created on: Nov 5, 2026
 *      Author: thait
 */
#include"led.h"
#include"main.h"


// --- Hàm hiển thị số trên 7-segment ---
static const int segMap[10][4] = {
    {0, 0, 0, 0}, //0
    {0, 0, 0, 1}, //1
    {0, 0, 1, 0}, //2
    {0, 0, 1, 1}, //3
    {0, 1, 0, 0}, //4
    {0, 1, 0, 1}, //5
    {0, 1, 1, 0}, //6
    {0, 1, 1, 1}, //7
    {1, 0, 0, 0}, //8
    {1, 0, 0, 1}  //9
};

// Hàm chung để hiển thị số trên một 7-segment
void setSEG(GPIO_TypeDef* port_a, uint16_t pin_a,
            GPIO_TypeDef* port_b, uint16_t pin_b,
            GPIO_TypeDef* port_c, uint16_t pin_c,
            GPIO_TypeDef* port_d, uint16_t pin_d,
            int num) {
    if(num < 0) num = 0;
    if(num > 9) num = 9;

    HAL_GPIO_WritePin(port_a, pin_a, segMap[num][0]);
    HAL_GPIO_WritePin(port_b, pin_b, segMap[num][1]);
    HAL_GPIO_WritePin(port_c, pin_c, segMap[num][2]);
    HAL_GPIO_WritePin(port_d, pin_d, segMap[num][3]);
}

// --- Các hàm hiển thị số riêng cho từng 7-segment ---
void setValueSEG0(int num) {
    setSEG(a1_GPIO_Port, a1_Pin, b1_GPIO_Port, b1_Pin,
           c1_GPIO_Port, c1_Pin, d1_GPIO_Port, d1_Pin, num);
}

void setValueSEG1(int num) {
    setSEG(a2_GPIO_Port, a2_Pin, b2_GPIO_Port, b2_Pin,
           c2_GPIO_Port, c2_Pin, d2_GPIO_Port, d2_Pin, num);
}

void setValueSEG2(int num) {
    setSEG(a3_GPIO_Port, a3_Pin, b3_GPIO_Port, b3_Pin,
           c3_GPIO_Port, c3_Pin, d3_GPIO_Port, d3_Pin, num);
}

void setValueSEG3(int num) {
    setSEG(a4_GPIO_Port, a4_Pin, b4_GPIO_Port, b4_Pin,
           c4_GPIO_Port, c4_Pin, d4_GPIO_Port, d4_Pin, num);
}

// --- Hàm hiển thị số 2 chữ số ---
void displayrow(int num) {
    setValueSEG0(num / 10);
    setValueSEG1(num % 10);
}

void displaycol(int num) {
    setValueSEG2(num / 10);
    setValueSEG3(num % 10);
}
