#include "SSD1306.h"
#include "SSD1306I2C.h"
#include "fonts.h"
#include <stdint.h>
#include <string.h>

SSD1306_State State = SSD1306_IDLE;


SSD1306_Typedef *SSD1306_temp_copy = NULL;




SSD1306_Status_t SSD1306_Init(SSD1306_Typedef *SSD1306, I2C_HandleTypeDef *hi2c, uint8_t i2c_address)
{
    if (SSD1306 == NULL || hi2c == NULL)
    {
        return SSD1306_ERROR;
    }
    SSD1306_temp_copy = SSD1306;

    SSD1306->hi2c = hi2c;
    SSD1306->i2c_address = i2c_address;
    SSD1306->write_command = SSD1306_write_command;
    SSD1306->write_data = SSD1306_write_data;

    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_ChargePump(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_CHARGE_PUMP, SSD1306_CHARGE_PUMP_ENABLE};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_SetDisplayON(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_ON};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}
SSD1306_Status_t SSD1306_SetDisplayOFF(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_OFF};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_Setcontrast(SSD1306_Typedef *SSD1306, uint8_t contrast)
{
    uint8_t commands[] = {SSD1306_CMD_SET_CONTRAST, contrast};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t Filldisplay(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_ENTIRE_DISPLAY_ON};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SetResumeRAMContent(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_ENTIRE_DISPLAY_RESUME};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SetInverse(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_SET_INVERSE_DISPLAY};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    SSD1306->inverted = SSD1306_Inversed;
    return SSD1306_OK;
}

SSD1306_Status_t SetNormal(SSD1306_Typedef *SSD1306)
{
    uint8_t commands[] = {SSD1306_CMD_SET_NORMAL_DISPLAY};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    SSD1306->inverted = SSD1306_NotInverted;
    return SSD1306_OK;
}

SSD1306_Status_t SetAdressingMode(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    uint8_t commands[] = {SSD1306_CMD_SET_MEM_ADDR_MODE, mode};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SetColumnAddress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end)
{
    uint8_t commands[] = {SSD1306_CMD_SET_COL_ADDR, start, end};
    if (SSD1306->write_command(SSD1306, commands, 3) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SetPageAdress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end)
{
    uint8_t commands[] = {SSD1306_CMD_SET_PAGE_ADDR, start, end};
    if (SSD1306->write_command(SSD1306, commands, 3) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_Write_pixel(SSD1306_Typedef *SSD1306, uint8_t x, uint8_t y, uint8_t color)
{
    if (x >= WIDTH || y >= HEIGHT)
    {
        return SSD1306_ERROR;
    }
    SSD1306->current_x = x;
    SSD1306->current_y = y;
    uint16_t index = x + ((y / 8) * WIDTH);
    if (SSD1306->inverted == SSD1306_NotInverted)
    {
        if (color)
        {

            SSD1306->buffer[index] |= 1 << y % 8;
        }
        else
        {
            SSD1306->buffer[index] &= ~(1 << y % 8);
        }
        return SSD1306_OK;
    }
    else
    {
        if (color)
        {
            SSD1306->buffer[index] &= ~(1 << y % 8);
        }
        else
        {
            SSD1306->buffer[index] |= 1 << y % 8;
        }
        return SSD1306_OK;
    }
}

SSD1306_Status_t SSD1306_Putc(SSD1306_Typedef *SSD1306, char c, uint8_t x, uint8_t y)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    /* Calculate index in buffer */
    if (x >= WIDTH || y >= HEIGHT)
    {
        return SSD1306_ERROR;
    }
    for (int i = 0; i < SSD1306->Font->height; i++)
    {
        uint16_t data = SSD1306->Font->data[(c - 32) * SSD1306->Font->height + i];
        for (int j = 0; j < SSD1306->Font->width; j++)
        {
            if ((data << j) & 0x8000)
            {
                if (SSD1306_Write_pixel(SSD1306, x + j, y + i, 1) != SSD1306_OK)
                {
                    return SSD1306_ERROR;
                }
            }
            else
            {
                if (SSD1306_Write_pixel(SSD1306, x + j, y + i, 0) != SSD1306_OK)
                {
                    return SSD1306_ERROR;
                }
            }
        }
    }

    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_Puts(SSD1306_Typedef *SSD1306, char *str, uint8_t x, uint8_t y)
{
    while (*str)
    {
        
        SSD1306_Putc(SSD1306, *str, x, y);
        x += SSD1306->Font->width + 1;
        if (x + SSD1306->Font->width >= WIDTH)
        {
            x = 0; /* Wrap to start of next line */
            y += SSD1306->Font->height + 1;
            
        }
        str++;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_RefreshScreen(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if(State == SSD1306_TRANSMITTING){
        return SSD1306_BUSY;
    }
    State = SSD1306_TRANSMITTING;
    
    if (SSD1306->write_data(SSD1306, SSD1306->buffer, HEIGHT * WIDTH / 8) != SSD1306_OK)
    {
        State = SSD1306_IDLE;
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_Clearscreen(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_ERROR;
    }
    memset(SSD1306->buffer, 0, HEIGHT * WIDTH / 8);
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_FlipHorizontalMode(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_CMD_SET_SEG_REMAP_FLIP || mode != SSD1306_CMD_SET_SEG_REMAP_NORMAL)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {mode};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_FlipverticalMode(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_CMD_SET_COM_SCAN_REMAPPED || mode != SSD1306_CMD_SET_COM_SCAN_NORMAL)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {mode};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}
// It limits the actual rows used by display. Multiplex ration of 32 means that only upper 32 Rows will be used
SSD1306_Status_t SSD1306_SetMultiplexRation(SSD1306_Typedef *SSD1306, uint8_t ratio)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (ratio > SSD1306_MUX_RATIO_64 || ratio < 1)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_MUX_RATIO, ratio};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_SetDisplayOffset(SSD1306_Typedef *SSD1306, uint8_t offset)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (offset > 63)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_OFFSET, offset};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_SetComPinsConfig(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_COM_PINS_SEQ_NO_REMAP ||
        mode != SSD1306_COM_PINS_ALT_NO_REMAP ||
        mode != SSD1306_COM_PINS_SEQ_REMAP ||
        mode != SSD1306_COM_PINS_ALT_REMAP)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_COM_PINS_CONFIG, mode};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_SetDisplayStartLine(SSD1306_Typedef *SSD1306, uint8_t line)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (line > 63)
    {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {SSD1306_SET_DISPLAY_START_LINE_COMMAND(line)};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

SSD1306_Status_t SSD1306_Transfer_Complete(I2C_HandleTypeDef *hi2c){
    if (hi2c == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (hi2c != SSD1306_temp_copy->hi2c)
    {
        return SSD1306_ERROR;
    }
    if (State == SSD1306_TRANSMITTING)
    {
        State = SSD1306_READY;
    }
    return SSD1306_OK;


}

