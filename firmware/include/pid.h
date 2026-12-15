#ifndef PID_H
#define PID_H

#include <stdint.h>

typedef struct{
    int16_t kp;
    int16_t ki;
    int16_t kd;

    int32_t integral;
    int16_t pref_temp;
    uint8_t is_first_run;
}PidController;

void pid_reset(PidController *pid, int16_t kp, int16_t ki, int16_t kd);

uint8_t pid_compute(PidController *pid, int16_t setpoint, int16_t current_temp, uint8_t max_power);



#endif