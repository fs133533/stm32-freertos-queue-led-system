//
// Created by c on 2026/10/23.
//
#include "Protocol.h"
#include  "FreeRTOS.h"
#include "main.h"
#include "queue.h"
#include "stm32f1xx_hal_gpio.h"


typedef enum {
    WAIT_HEADER=0,
    GET_COLOR,
    GET_MODE,
    WAIT_TAIL
} ParseState_t;
static Cmd_t tempcmd;
static ParseState_t rxState=WAIT_HEADER;
void Protocol_ReceiveByte(uint8_t rxbyte) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch (rxState) {
        case WAIT_HEADER:if (rxbyte==0xAA) {

            rxState=GET_COLOR;
        }
            break;
        case GET_COLOR:if (rxbyte==0x01) {
            rxState=GET_MODE;
            tempcmd.color=COLOR_RED;
        }else if (rxbyte==0x02) {
            rxState=GET_MODE;
            tempcmd.color=COLOR_BLUE;
        }else if (rxbyte==0x03) {
            rxState=GET_MODE;
            tempcmd.color=COLOR_WHITE;
        }else if (rxbyte==0x04) {
            rxState=GET_MODE;
            tempcmd.color=COLOR_GREEN;
        }else {
            rxState=WAIT_HEADER;
        }
            break;
        case GET_MODE:if (rxbyte==0x01) {
            rxState=WAIT_TAIL;
            tempcmd.mode=MODE_ON;
        }else if (rxbyte==0x02) {
            rxState=WAIT_TAIL;
            tempcmd.mode=MODE_BREATH;
        }else if (rxbyte==0x03) {
            rxState=WAIT_TAIL;
            tempcmd.mode=MODE_BLINK;
        }else if (rxbyte==0x04) {
            rxState=WAIT_TAIL;
            tempcmd.mode=MODE_OFF;
        }else {
            rxState=WAIT_HEADER;
        }
            break;
        case WAIT_TAIL:if (rxbyte==0x55) {

            xQueueSendFromISR(CommandQueue, &tempcmd,&xHigherPriorityTaskWoken);

        }
            rxState=WAIT_HEADER;
            break;
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

}