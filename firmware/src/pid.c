#include "pid.h"

void pid_reset(PidController *pid, int16_t kp, int16_t ki, int16_t kd){
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0;
    pid->pref_temp = 0;
    pid->is_first_run = 1;
}

uint8_t pid_compute(PidController *pid, int16_t setpoint, int16_t current_temp, uint8_t max_power){
    int16_t error = setpoint - current_temp;
    int32_t p_term = (int32_t)pid->kp * error;
    int32_t d_term = 0;
    if(!pid->is_first_run){
        int16_t temp_diff = current_temp - pid->pref_temp;
        d_term = -(int32_t)pid->kd * temp_diff;
    }
    pid->pref_temp = current_temp;
    pid->is_first_run = 0;

    if(error > -50 && error < 50){
        pid->integral += (int32_t)pid->ki * error;
    
        int32_t max_i = (int32_t)max_power * 10;
        if(pid->integral > max_i){
            pid->integral = max_i;
        }
        else if(pid->integral < 0){
            pid->integral = 0;
        }
    }
    else if(error <= -50){
        pid->integral = 0;
    }

    int32_t output = (p_term + pid->integral + d_term) / 10;
    if(output > (int32_t)max_power){
        output = max_power;
    }
    else if(output < 0){
        output = 0;
    }

    return (uint8_t)output;
}