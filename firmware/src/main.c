#include "config.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include "buttons.h"
#include "lcd1602.h"
#include "ds18b20.h"
#include "control.h"
#include "power_mon.h"

static volatile uint8_t sys_tick_flag = 0;

ISR(TIMER0_OVF_vect){
    sys_tick_flag = 1;
}

static void timer0_systick_init(void){
    TCCR0 = (1 << CS00) | (1 << CS01);
    TIMSK |= (1 << TOIE0);
}

static void pwm_heater_init(void){
    HEATER_DDR = (1 << HEATER_BIT);
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM12) | (1 << WGM13) | (1 << CS10) | (1 << CS12);
    ICR1 = 3904;
    OCR1A = 0;
}

int main(){
    uint8_t reset_couse = MCUCSR;
    MCUCSR = 0;
    wdt_disable();

    pwm_heater_init();
    timer0_systick_init();
    lcd_init();
    control_init();
    buttons_init();
    power_mon_init();

    if(reset_couse & (1 << WDRF)){
        control_report_wdt_reset();
    }

    wdt_enable(WDTO_1S);
    sei();

    ds18b20_start_conversion();
    uint8_t tick_cnt = 0;


    while(1){
        if(!sys_tick_flag){
            continue;
        }
        sys_tick_flag = 0;

        wdt_reset();
        tick_cnt++;

        ButtonEvent btn = buttons_poll();
        const SystemStatus *st = control_get_status();

        if(btn == BTN_EVENT_START){
            control_start_stop();
        }
        else if(btn == BTN_EVENT_UP){
            control_set_target_temp(st->target_temp + 1);
        }
        else if(btn == BTN_EVENT_DOWN){
            control_set_target_temp(st->target_temp - 1);
        }
        else if(btn == BTN_EVENT_PROFILE){
            control_next_profile();
        }
        
        if((tick_cnt % 12) == 0){
            lcd_render_status(control_get_status());
        }
        
        if(tick_cnt >= 61){
            tick_cnt = 0;
            int16_t temp = ds18b20_read_temp();
            control_update_temp(temp);
            control_update_vcc(power_mon_read_vcc_mv());
            control_tick();

            ds18b20_start_conversion();
        }
    }
}









































