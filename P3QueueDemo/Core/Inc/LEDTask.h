//
// Created by c on 2026/10/25.
//

#ifndef P3QUEUEDEMO_LEDTASK_H
#define P3QUEUEDEMO_LEDTASK_H
typedef struct {
    LedColor_t color;
    uint32_t tim_channel;
    LedMode_t mode;
    uint16_t speed_ms;
    uint32_t last_toggle_time;
    uint32_t last_time;
    uint16_t duty_cycle;

} LED_Handle_t;
void Execute_Pin_mode(LED_Handle_t *led);

void LED_Task_Loop(void);

#endif //P3QUEUEDEMO_LEDTASK_H
