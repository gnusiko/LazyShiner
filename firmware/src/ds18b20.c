
#include "ds18b20.h"
#include "onewire.h"
#include <util/crc16.h>
#define CMD_SKIP_ROM        0xCC    // Ack all device
#define CMD_CONVERT_T       0X44    // Measuremen temperature
#define CMD_READ_SCRATCHPAD 0XBE    // Request device memory

uint8_t ds18b20_start_conversion(void){         // Order for measure of temperature
    if(! ow_reset()){
        return 0;
    }
    ow_write_byte(CMD_SKIP_ROM);
    ow_write_byte(CMD_CONVERT_T);
    return 1;
}

int16_t ds18b20_read_temp(void){
    if(! ow_reset()){
        return DS18B20_ERR_NO_DEV;
    }
    ow_write_byte(CMD_SKIP_ROM);
    ow_write_byte(CMD_READ_SCRATCHPAD);

    uint8_t scratchpad[9];
    uint8_t crc = 0;

    for(uint8_t i = 0; i < 9; i++){
        scratchpad[i] = ow_read_byte();
    }

    for(uint8_t i = 0; i < 8; i++){
        crc = _crc_ibutton_update(crc, scratchpad[i]);
    }

    if(crc != scratchpad[8]){
        return DS18B20_ERR_CRC;
    }

    int16_t raw = ((int16_t)scratchpad[1] << 8) | scratchpad[0];
    return (raw * 5) / 8;
}