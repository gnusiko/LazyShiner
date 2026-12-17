#include "power_mon.h"
#include <avr/io.h>
#include <util/delay.h>

void power_mon_init(void){
    ADMUX = (1 << REFS0) | (1 << MUX3) | (1 <<MUX2) | (1 << MUX1);
    ADCSRA = (1 << ADEN) | (1 << ADPS0) | (1 << ADPS1);
}

uint16_t power_mon_read_vcc_mv(void){
    ADMUX = (1 << REFS0) | (1 << MUX3) | (1 <<MUX2) | (1 << MUX1);
    _delay_ms(1);
    
    ADCSRA |= (1 << ADSC);
    while(ADCSRA &(1 << ADSC));
    (void)ADC;

    ADCSRA |= (1 << ADSC);
    uint16_t adc_val = ADC;

    if(adc_val == 0){
        return 0;
    }
    return (uint16_t)(1331200UL / adc_val);
}