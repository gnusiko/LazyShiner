#include "control.h"
#include "ds18b20.h"
#include "pid.h"
#include "power_mon.h"
#include <avr/io.h>

#define PWM_TOP_VALUE       3904
#define EEPROM_MAGIC        0x5AA5

static const ProfileConfig profiles[PROFILE_COUNT]={
    {"06L", 785,  200,  950,  980,  60,  300, 20, 1, 40},
    {"20L", 785,  200,  950,  980,  100, 300, 20, 1, 40},
    {"YST", 300,  200,  360,  380,  15,  150, 10, 1, 80},
    {"MAS", 640,  200,  670,  690,  40,  250, 15, 1, 70},
    {"CAL", 1000, 1000, 1000, 1060, 60,  0,   0,  0, 0}
};

typedef struct{
    uint16_t magic;
    uint8_t profile;
    int16_t temp_offset;
}EepromSettings;

static EepromSettings EEMEM ee_settings;

static SystemStatus sys;

static PidController heater_pid; 

static void apply_heater_power(uint8_t persent){
    if(persent > 100)   persent = 100;
    sys.power_pct = persent;
    OCR1A = ((uint32_t)PWM_TOP_VALUE * persent) / 100;
}

static void apply_profile(ProfileType p){
    if(p >= PROFILE_COUNT){
        p = PROFILE_6L;
    }
    sys.profile = p;
    sys.target_temp = profiles[p].default_temp;
}

static void save_settings_to_eeprom(void){
    EepromSettings tmp;
    tmp.magic = EEPROM_MAGIC;
    tmp.profile = (uint8_t)sys.profile;
    tmp.temp_offset = sys.temp_offset;
    eeprom_update_block(&tmp, &ee_settings, sizeof(EepromSettings));
}

static void load_settings_from_eeprom(void) {
    eeprom_busy_wait();
    uint16_t magic = eeprom_read_word(&ee_settings.magic);
    uint8_t  prof  = eeprom_read_byte(&ee_settings.profile);
    int16_t  offs  = (int16_t)eeprom_read_word((uint16_t*)&ee_settings.temp_offset);

    if (magic != EEPROM_MAGIC || prof >= PROFILE_COUNT) {
        sys.temp_offset = 0;
        apply_profile(PROFILE_6L);
        save_settings_to_eeprom();
    } else {
        sys.temp_offset = offs;
        apply_profile((ProfileType)prof);
    }
}


void control_init(void){
    sys.state = STATE_IDLE;
    sys.error = ERR_NONE;
    sys.current_temp = 0;
    load_settings_from_eeprom();
    apply_heater_power(0);
}

void control_update_temp(int16_t raw_temp){
    if(raw_temp <= DS18B20_ERR_CRC){
        sys.current_temp = raw_temp;
    }
    else{
        sys.current_temp = raw_temp + sys.temp_offset;
    }
}

void control_update_vcc(uint16_t vcc_mv){
    sys.vcc_mv = vcc_mv;
}

void control_calibrate_boiling(void){
    if(sys.current_temp > DS18B20_ERR_CRC){
        int16_t raw_temp = sys.current_temp - sys.temp_offset;
        int16_t new_offset = 1000 - raw_temp;
        if(new_offset >= -100 && new_offset <= 100){
            sys.temp_offset = new_offset;
            sys.current_temp = 1000;
            save_settings_to_eeprom();
        }
    }
}

void control_set_target_temp(int16_t temp_deci){
    const ProfileConfig *cfg = &profiles[sys.profile];

    if(temp_deci < cfg->min_temp){
        sys.target_temp = cfg->min_temp;
    }
    else if (temp_deci > cfg->max_temp){
        sys.target_temp = cfg->max_temp;
    }
    else{
        sys.target_temp = temp_deci;
    }
}

void control_next_profile(void){
    if(sys.state == STATE_IDLE){
        ProfileType next = (sys.profile + 1) % PROFILE_COUNT;
        apply_profile(next);
    }
}

void control_start_stop(void){
    const ProfileConfig *cfg = &profiles[sys.profile];
    pid_reset(&heater_pid, cfg->kp, cfg->ki, cfg->kd);
    if(sys.state == STATE_ALARM){
        sys.error = ERR_NONE;
        sys.state = STATE_IDLE;
        apply_heater_power(0);
    }
    else if(sys.state == STATE_IDLE){
        if(sys.profile != PROFILE_CALIB){
            save_settings_to_eeprom();
        }
        sys.state = STATE_HEATUP;
    }
    else{
        if(sys.profile == PROFILE_CALIB){
            control_calibrate_boiling();
        }
        sys.state = STATE_IDLE;
        apply_heater_power(0);
    }
}

void control_tick(void){
    static uint8_t err_cnt = 0;
    const ProfileConfig *cfg = &profiles[sys.profile];
    if(sys.vcc_mv > 0 && sys.vcc_mv < VCC_MIN_SAFE_MV){
        sys.state = STATE_ALARM;
        sys.error = ERR_LOW_VOLTAGE;
    }
    if(sys.state == STATE_HEATUP || sys.state == STATE_WORK){
        if(sys.current_temp == DS18B20_ERR_NO_DEV){
            err_cnt++;
            if(err_cnt >= 2){
                sys.error = ERR_SENSOR_LOST;
                sys.state = STATE_ALARM;
            }
        }
        else if(sys.current_temp == DS18B20_ERR_CRC){
            err_cnt++;
            if(err_cnt >= 5){
                sys.error = ERR_SENSOR_CRC;
                sys.state = STATE_ALARM;
            }
            return;
        }
        else{
            err_cnt = 0;
        }   
        if(sys.current_temp >= cfg->max_alarm_temp){
            sys.error = ERR_OVERHEAT;
            sys.state = STATE_ALARM;
        }
    }

    switch (sys.state) {
            case STATE_IDLE:
                apply_heater_power(0);
                break;
            case STATE_ALARM:
                apply_heater_power(0);
                
                break;

            case STATE_HEATUP: {
                if(sys.profile == PROFILE_CALIB){
                    apply_heater_power(cfg->max_power);
                }
                int16_t diff = sys.target_temp - sys.current_temp;
                if (diff <= cfg->approach_delta) {
                    sys.state = STATE_WORK;
                } else {
                    apply_heater_power(cfg->max_power);
                }
                break;
            }

            case STATE_WORK: {
                uint8_t pwr = pid_compute(&heater_pid, sys.target_temp, sys.current_temp, cfg->max_power);
                apply_heater_power(pwr);
                /*
                int16_t diff = sys.target_temp - sys.current_temp;
                if (diff <= 0) {
                    apply_heater_power(0);
                } else {
                    uint16_t calc_power = ((uint16_t)diff * cfg->max_power) / cfg->approach_delta;
                    uint8_t min_pwr = (cfg->max_power < 10) ? cfg->max_power : 10;
                    if (calc_power < min_pwr) {
                        calc_power = min_pwr;
                    }
                    apply_heater_power((uint8_t)calc_power);
                }
                */
                break;
            }
    }

}

void control_report_wdt_reset(void){
    sys.error = ERR_WATCHDOG;
    sys.state = STATE_ALARM;
    apply_heater_power(0);
}

const SystemStatus *control_get_status(void){
    return &sys;
}
const ProfileConfig *control_get_active_profile(void){
    return &profiles[sys.profile];
}