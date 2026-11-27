//
// Created by c on 2026/10/20.
//

#ifndef P3QUEUEDEMO_TYPES_H
#define P3QUEUEDEMO_TYPES_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"
typedef  enum{SYS_STATE_OFF=0,SYS_STATE_ON=1} SysState_t;
typedef enum{COLOR_NONE=0,COLOR_RED,COLOR_WHITE,COLOR_BLUE,COLOR_GREEN} LedColor_t;
typedef enum{MODE_OFF=0,MODE_ON,MODE_BREATH,MODE_BLINK} LedMode_t;
typedef enum {ACTION_ALL_OFF=0,ACTION_ALL_ON=1} LedAction_t;


typedef struct {
    LedColor_t color;
    LedMode_t mode;
    uint16_t speed_ms;
    LedAction_t action;
} Cmd_t;

extern volatile SysState_t g_Sys_state;
extern volatile uint8_t Key_Pressed_Flag;
extern QueueHandle_t CommandQueue;
extern QueueHandle_t LEDQueue;
#endif //P3QUEUEDEMO_TYPES_H
