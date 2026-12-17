
#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>
#include <avr/eeprom.h>


typedef enum{
    STATE_IDLE = 0,
    STATE_HEATUP,
    STATE_WORK,
    STATE_ALARM
}SystemState;

typedef enum{
    PROFILE_6L = 0,
    PROFILE_20L,
    PROFILE_YEAST,
    PROFILE_MASH,
    PROFILE_CALIB,
    PROFILE_COUNT
}ProfileType;

typedef enum{
    ERR_NONE = 0,
    ERR_SENSOR_LOST,
    ERR_SENSOR_CRC,
    ERR_OVERHEAT,
    ERR_WATCHDOG,
    ERR_LOW_VOLTAGE
}ErrorCode;

typedef struct{
    const char *name;
    int16_t     default_temp;
    int16_t     min_temp;
    int16_t     max_temp;
    int16_t     max_alarm_temp;
    uint8_t     max_power;
    int16_t     approach_delta;
    int16_t     kp;
    int16_t     ki;
    int16_t     kd;
}ProfileConfig;

typedef struct{
    SystemState state;
    ProfileType profile;
    ErrorCode   error;
    int16_t     current_temp;
    int16_t     target_temp;
    int16_t     temp_offset;
    uint8_t     power_pct;
    uint16_t    vcc_mv;
}SystemStatus;


void control_init(void);

void control_tick(void);

void control_update_temp(int16_t temp_deci);
void control_update_vcc(uint16_t vcc_mv);
void control_calibrate_boiling(void);
void control_set_target_temp(int16_t temp_deci);
void control_next_profile(void);
void control_start_stop(void);
void control_report_wdt_reset(void);

const SystemStatus *control_get_status(void);
const ProfileConfig *control_get_active_profile(void);

#endif // CONTROL_H