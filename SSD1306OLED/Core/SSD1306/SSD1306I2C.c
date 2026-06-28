#include "SSD1306I2C.h"
#include "SSD1306.h"
#include "i2c.h"
#include <stdint.h>
#include <string.h>
SSD1306_Status_t SSD1306_write_command(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len){
    uint8_t buffer[32];
    uint8_t i;

    /* Prevent buffer overflow. Adjust 32U if you need to send longer arrays at once. */
    if (len >= 32U) {
        return SSD1306_ERROR; 
    }

    /* Build the array with the control byte first, then copy the commands */
    buffer[0] = SSD1306_SEND_COMMAND;
    for (i = 0U; i < len; i++) {
        buffer[i + 1U] = commands[i];
    }

    /* Transmit the total length (len + 1) */
    if (HAL_I2C_Master_Transmit(SSD1306->hi2c, SSD1306->i2c_address, buffer, (uint16_t)(len + 1U), 1000) != HAL_OK) {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_write_data(SSD1306_Typedef *SSD1306, uint8_t* data, uint16_t len){
    uint8_t buffer[(HEIGHT * WIDTH / 8)+1];
    buffer[0] = SSD1306_SEND_DATA;
    memcpy((void*)&buffer[1], (void*)data, len);
    if (HAL_I2C_Master_Transmit(SSD1306->hi2c, SSD1306->i2c_address, buffer, (uint16_t)(len + 1U), 1000) != HAL_OK) {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;

    

}