#include "husky.h"
#include "servo.h"
#include <string.h>

extern UART_HandleTypeDef huart3;

typedef struct
{
    uint16_t xCenter;
    uint16_t yCenter;
    uint16_t width;
    uint16_t height;
    uint16_t id;
} HuskyBlock;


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
}



static uint16_t husky_u16(uint8_t low, uint8_t high)
{
    return (uint16_t)(low | (high << 8));
}

uint8_t getx(HuskyBlock *block)
{
    uint8_t req[] = {0x55, 0xAA, 0x11, 0x00, 0x21, 0x31};
    uint8_t rx[16];

    if (block == NULL)
        return 0;

    if (HAL_UART_Transmit(&huart3, req, sizeof(req), 100) != HAL_OK)
        return 0;

    if (HAL_UART_Receive(&huart3, rx, 16, 200) != HAL_OK)
        return 0;


    if (rx[0] != 0x55 || rx[1] != 0xAA || rx[2] != 0x11 || rx[4] != 0x29)
        return 0;

    uint16_t count = husky_u16(rx[5], rx[6]);

    if (count == 0)
        return 0;

    if (HAL_UART_Receive(&huart3, rx, 16, 200) != HAL_OK)
        return 0;

    if (rx[0] != 0x55 || rx[1] != 0xAA || rx[2] != 0x11 || rx[4] != 0x2A)
        return 0;

    block->xCenter = husky_u16(rx[5],  rx[6]);
    block->yCenter = husky_u16(rx[7],  rx[8]);
    block->width   = husky_u16(rx[9],  rx[10]);
    block->height  = husky_u16(rx[11], rx[12]);
    block->id      = husky_u16(rx[13], rx[14]);

    return 1;
}

void followface(void)
{
    HuskyBlock block;
    static uint8_t pos = 90;

    if (Husky_RequestBlockAndReadX(&block))
    {
        if (block.xCenter < 140)
        {
            if (pos <= 175)
            {
                pos += 5;
            }
            set_pos(19, pos);
        }
        else if (block.xCenter > 180)
        {
            if (pos >= 5)
            {
                pos -= 5;
            }
            set_pos(19, pos);
        }
        else
        {
            set_pos(19, pos);
        }
    }
    else
    {
        // nichts erkannt
    }
}

