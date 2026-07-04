#include "SSD1306I2C.h"
#include "SSD1306.h"
#include "i2c.h"
#include <stdint.h>
#include <string.h>
/* DMA buffer: first byte is control byte (DATA), rest is payload */
static uint8_t dma_buffer[(HEIGHT * WIDTH / 8) + 1] = { SSD1306_SEND_DATA };
static uint8_t command_dma_buffer[32] = { SSD1306_SEND_COMMAND };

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
SSD1306_Status_t SSD1306_write_commandDMA(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len){
  
    /* Prevent buffer overflow. Adjust 32U if you need to send longer arrays at once. */
    if (len >= 32U) {
        return SSD1306_ERROR; 
    }

    /* Build the array with the control byte first, then copy the commands */
    memcpy((void*)&command_dma_buffer[1], (void*)commands, len);
    
    
    /* Transmit the total length (len + 1) */
    if (HAL_I2C_Master_Transmit_DMA(SSD1306->hi2c, SSD1306->i2c_address, command_dma_buffer, (uint16_t)(len + 1U)) != HAL_OK) {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_write_data(SSD1306_Typedef *SSD1306, uint8_t* data, uint16_t len){
    memcpy((void*)&dma_buffer[1], (void*)data, len);
    if (HAL_I2C_Master_Transmit_DMA(SSD1306->hi2c, SSD1306->i2c_address, dma_buffer, (uint16_t)(len + 1U)) != HAL_OK) {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;

    

}

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c){
    if (hi2c != NULL){
         SSD1306_Callback_TransferComplete(hi2c);
    
    }
}