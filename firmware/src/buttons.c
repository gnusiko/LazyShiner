#include "buttons.h"
#include "config.h"

#define REPEAD_DELAY_TICKS 30
#define REPEAD_RATE_TICKS  6

void buttons_init(void){
    BTN_DDR &= ((1 << BTN_START) | (1 << BTN_DOWN) | (1 << BTN_UP) | (1 << BTN_PROFIL));
    BTN_PORT |= (1 << BTN_START) | (1 << BTN_DOWN) | (1 << BTN_UP) | (1 << BTN_PROFIL);
}

ButtonEvent buttons_poll(void){
    static uint8_t pref_state = 0xFF;
    static uint8_t hold_ticks = 0;

    uint8_t current_state = BTN_PIN;
    ButtonEvent event = BTN_EVENT_NONE;

    if(!(current_state &(1 << BTN_PROFIL)) && (pref_state & (1 << BTN_PROFIL))){
        event = BTN_EVENT_PROFILE;
        hold_ticks = 0;
    }
    else if (!(current_state & (1 << BTN_START)) && (pref_state & (1 << BTN_START))){
        event = BTN_EVENT_START;
        hold_ticks = 0;
    }
    else if (!(current_state & (1 << BTN_UP)) && (pref_state & (1 << BTN_UP))){
        event = BTN_EVENT_UP;
        hold_ticks = 0;
    }
    else if (!(current_state & (1 << BTN_DOWN)) && (pref_state & (1 << BTN_DOWN))){
        event = BTN_EVENT_DOWN;
        hold_ticks = 0;
    }
    else if(!(current_state &(1 << BTN_UP)) || !(current_state &(1 << BTN_DOWN))){
        hold_ticks++;
        if(hold_ticks >= REPEAD_DELAY_TICKS){
            hold_ticks = REPEAD_DELAY_TICKS - REPEAD_RATE_TICKS;
            if(!(current_state &(1 << BTN_UP))){
                event = BTN_EVENT_UP;
            }
            else{
                event = BTN_EVENT_DOWN;
            }
        }
    }
    else{
        hold_ticks = 0;
    }
    pref_state = current_state;
    return event;
}
