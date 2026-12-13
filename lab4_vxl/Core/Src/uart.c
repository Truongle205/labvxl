
#include "main.h"
#include <stdio.h>

extern UART_HandleTypeDef huart1;

int _write(int file, char *ptr, int len)
{
    (void)file;

    HAL_UART_Transmit(&huart1,
                      (uint8_t *)ptr,
                      (uint16_t)len,
                      1000);

    return len;
}
