#include "FreeRTOS.h"
#include "queue.h"
#include "main.h"
#include "Types.h"
#include "task.h"
// Created by c on 2026/10/25.
//
#include "LEDTask.h"
#include "math.h"
extern TIM_HandleTypeDef htim2;


LED_Handle_t leds[4]={
    {COLOR_RED,TIM_CHANNEL_1,MODE_OFF,0,0,0,0},
    {COLOR_BLUE,TIM_CHANNEL_2,MODE_OFF,0,0,0,0},
    {COLOR_GREEN,TIM_CHANNEL_3,MODE_OFF,0,0,0,0},
    {COLOR_WHITE,TIM_CHANNEL_4,MODE_OFF,0,0,0,0},
};

void LED_Task_Loop(void) {
    Cmd_t receive_cmd;
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);
    for (int i=0;i<4;i++) {
        leds[i].mode=MODE_OFF;
    }
    while (1) {
        if (xQueueReceive(LEDQueue,&receive_cmd,10 ) == pdTRUE) {
            if (receive_cmd.action==ACTION_ALL_OFF) {
                for (int i=0;i<4;i++) {
                    leds[i].mode=MODE_OFF;
                }
            }else{
                switch (receive_cmd.color) {
                    case COLOR_RED:leds[0].mode=receive_cmd.mode;
                        leds[0].speed_ms=receive_cmd.speed_ms;
                        break;
                    case COLOR_GREEN:leds[2].mode=receive_cmd.mode;
                        leds[2].speed_ms=receive_cmd.speed_ms;
                        break;
                    case COLOR_BLUE:leds[1].mode=receive_cmd.mode;
                        leds[1].speed_ms=receive_cmd.speed_ms;
                        break;
                    case COLOR_WHITE:leds[3].mode=receive_cmd.mode;
                        leds[3].speed_ms=receive_cmd.speed_ms;
                        break;
                }
            }
        }
        for (int i=0;i<4;i++) {
            Execute_Pin_mode(&leds[i]);
        }
    }
}



void Execute_Pin_mode(LED_Handle_t *led) {
        switch (led->mode) {
            case MODE_OFF:
                __HAL_TIM_SET_COMPARE(&htim2,led->tim_channel,0);
                break;
            case MODE_ON:
                __HAL_TIM_SET_COMPARE(&htim2,led->tim_channel,999);
                break;
            case MODE_BLINK:
                if (HAL_GetTick()-led->last_toggle_time>=led->speed_ms) {
                    led->last_toggle_time=HAL_GetTick();
                    uint32_t current_duty=__HAL_TIM_GET_COMPARE(&htim2,led->tim_channel);
                    if (current_duty==0) {
                        current_duty=999;
                    }else {
                        current_duty=0;
                    }
                    __HAL_TIM_SET_COMPARE(&htim2,led->tim_channel,current_duty);
                }
                break;
            case MODE_BREATH:
                led->speed_ms=1000;
                if (HAL_GetTick()-led->last_time>=10){
                    led->last_time=HAL_GetTick();
                    float t=(float)(HAL_GetTick()%led->speed_ms)/led->speed_ms;
                    float duty_ratio=0.5*(sin(2*3.14159*t)+1);
                    uint16_t duty_cycle=(uint16_t)(duty_ratio*999);
                    __HAL_TIM_SET_COMPARE(&htim2,led->tim_channel,duty_cycle);




                }

        }
    }
