#include "CommandTask.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "Types.h"
#include "main.h"
#include "task.h"
// Created by c on 2026/10/23.
//


void Command_Task_Loop(void) {
    Cmd_t rx_cmd;
    Cmd_t tx_cmd;
    GPIO_PinState last_state=1;
    GPIO_PinState current_state=1;


    while (1){
        current_state = HAL_GPIO_ReadPin(Key_GPIO_Port,Key_Pin);
        if (last_state!=current_state) {
            vTaskDelay(pdMS_TO_TICKS(10));
            current_state=HAL_GPIO_ReadPin(Key_GPIO_Port,Key_Pin);
            if (current_state!=last_state) {
                Key_Pressed_Flag=1;
                last_state=current_state;
            }
        }

        if(xQueueReceive(CommandQueue,&rx_cmd,10)==pdTRUE) {
            tx_cmd=rx_cmd;
            if(Key_Pressed_Flag==1) {
                Toggle_Sys_state();
                Key_Pressed_Flag=0;
            }
                if (g_Sys_state==1) {
                    tx_cmd.action=ACTION_ALL_ON;

                    if(tx_cmd.mode==MODE_BLINK){
                        tx_cmd.speed_ms=500;
                    }else {
                        tx_cmd.speed_ms=0;
                    }
                    xQueueSend(LEDQueue,&tx_cmd,10);
                }
                else {
                    tx_cmd.action=ACTION_ALL_OFF;
                    xQueueSend(LEDQueue,&tx_cmd,10);
                }
            }

                }

        }



void Toggle_Sys_state(void) {
    if (g_Sys_state==SYS_STATE_OFF) {
        g_Sys_state=SYS_STATE_ON;
    }else if (g_Sys_state==SYS_STATE_ON) {
        g_Sys_state=SYS_STATE_OFF;
    }
}