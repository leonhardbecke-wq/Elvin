#include "husky.h"

extern UART_HandleTypeDef huart3;


uint8_t husky_knock(void)
{
    uint8_t knock[6] = {0x55, 0xAA, 0x11, 0x00, 0x2C, 0x3C};
    uint8_t resp[6];

    if (HAL_UART_Transmit(&huart3, knock, 6, 100) != HAL_OK)
        return 0;

    if (HAL_UART_Receive(&huart3, resp, 6, 500) != HAL_OK)
        return 0;

    if (resp[0] == 0x55 &&
        resp[1] == 0xAA &&
        resp[2] == 0x11 &&
        resp[3] == 0x00 &&
        resp[4] == 0x2E &&
        resp[5] == 0x3E)
    {
        return 1;
    }

    return 0;
}/*
 * husky.c
 *
 *  Created on: Apr 23, 2026
 *      Author: Leonhard
 */


