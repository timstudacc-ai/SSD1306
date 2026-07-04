#include "SSD1306.h"
#include "SSD1306I2C.h"
#include "fonts.h"
#include <stdint.h>
#include <string.h>

SSD1306_State SSD1306_GlobalState = SSD1306_READY;
SSD1306_Typedef *SSD1306_GlobalHandle = NULL;

/**
 * @brief  Initializes the SSD1306 driver and binds the hardware I2C handle.
 * @details Stores the I2C handle and device address, and links the hardware
 *          read/write abstraction layers to the structure.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  hi2c Pointer to the STM32 HAL I2C handle (e.g., &hi2c2).
 * @param  i2c_address The 8-bit shifted I2C hardware address of the display.
 * @retval SSD1306_Status_t SSD1306_OK on success, SSD1306_ERROR on null pointers.
 */
SSD1306_Status_t SSD1306_Init_Driver(SSD1306_Typedef *SSD1306, I2C_HandleTypeDef *hi2c, uint8_t i2c_address)
{
    if (SSD1306 == NULL || hi2c == NULL)
    {
        return SSD1306_ERROR;
    }
    SSD1306_GlobalHandle = SSD1306;

    SSD1306->hi2c = hi2c;
    SSD1306->i2c_address = i2c_address;
    SSD1306->write_command = SSD1306_write_command;
    SSD1306->write_data = SSD1306_write_data;
    SSD1306->write_command_dma = SSD1306_write_commandDMA;
    

    return SSD1306_OK;
}

/**
 * @brief  Enables the internal charge pump (0x8D).
 * @details Double-byte command required to generate the high voltage needed
 *          to turn on the OLED panel. Must be followed by SetDisplayON.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_ChargePump(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
   
    uint8_t commands[] = {SSD1306_CMD_CHARGE_PUMP, SSD1306_CHARGE_PUMP_ENABLE};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Turns the display ON (0xAF).
 * @details Exits sleep mode and activates the display in normal mode. Refer to Datasheet Page 28.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_DisplayON(SSD1306_Typedef *SSD1306)
{
     if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_ON};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Turns the display OFF (0xAE).
 * @details Enters sleep mode and turns off the global power state of the OLED panel.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_DisplayOFF(SSD1306_Typedef *SSD1306)
{
     if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_OFF};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets the contrast control step (0x81).
 * @details A double-byte command that selects 1 out of 256 contrast steps. Contrast
 *          increases as the value increases. Refer to Datasheet Page 28.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  contrast 8-bit contrast value (0x00 to 0xFF). Reset default is 0x7F.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_Contrast(SSD1306_Typedef *SSD1306, uint8_t contrast)
{
     if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_CONTRAST, contrast};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Forces the entire display ON (0xA5).
 * @details Overrides the RAM contents to turn every pixel ON. Refer to Datasheet Page 28.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_EntireDisplayON(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_ENTIRE_DISPLAY_ON};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Resumes display from RAM contents (0xA4).
 * @details Reverts the 0xA5 command, allowing the display to show the actual RAM data.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_EntireDisplayResume(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_ENTIRE_DISPLAY_RESUME};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets hardware-level display color inversion (0xA7).
 * @details Inverse display where 0 in RAM = ON, and 1 in RAM = OFF. Refer to Datasheet Page 28.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_InverseDisplay(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_INVERSE_DISPLAY};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    SSD1306->inverted = SSD1306_Inversed;
    return SSD1306_OK;
}

/**
 * @brief  Sets normal hardware-level display color mode (0xA6).
 * @details Normal display where 0 in RAM = OFF, and 1 in RAM = ON. Reset default.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_NormalDisplay(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_NORMAL_DISPLAY};
    if (SSD1306->write_command(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    SSD1306->inverted = SSD1306_NotInverted;
    return SSD1306_OK;
}

/**
 * @brief  Sets the memory addressing mode (0x20).
 * @details A double-byte command that configures how the RAM access pointer increments.
 *          Refer to Datasheet Page 30.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  mode 0x00 for Horizontal, 0x01 for Vertical, 0x02 for Page mode.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_AddressingMode(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_MEM_ADDR_MODE, mode};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets the column address bounds for horizontal/vertical modes (0x21).
 * @details A triple-byte command. Refer to Datasheet Page 30.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  start Start column address (0x00 minimum).
 * @param  end End column address (0x7F maximum).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_ColumnAddress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end)
{   if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_COL_ADDR, start, end};
    if (SSD1306->write_command(SSD1306, commands, 3) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets the page address bounds for horizontal/vertical modes (0x22).
 * @details A triple-byte command. Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  start Start page address (0x00 minimum).
 * @param  end End page address (0x07 maximum).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_PageAddress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_PAGE_ADDR, start, end};
    if (SSD1306->write_command(SSD1306, commands, 3) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Draws a single pixel into the software RAM buffer.
 * @details Translates a 2D (x, y) coordinate into the 1D buffer index. The SSD1306 
 *          RAM is structured in 8 horizontal "Pages". Each byte in a Page represents a 
 *          vertical column of 8 pixels. Therefore, the y-coordinate modulo 8 determines 
 *          which specific bit within that byte needs to be toggled.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  x The X coordinate (0 to WIDTH - 1).
 * @param  y The Y coordinate (0 to HEIGHT - 1).
 * @param  color 1 to draw the pixel, 0 to clear the pixel.
 * @retval SSD1306_Status_t SSD1306_OK on success, SSD1306_ERROR if out of bounds.
 */
SSD1306_Status_t SSD1306_Draw_Pixel(SSD1306_Typedef *SSD1306, uint8_t x, uint8_t y, uint8_t color)
{
    /* Out of bounds clipping shield. Rejecting pixels safely prevents buffer overflows. */
    if (x >= WIDTH || y >= HEIGHT)
    {
        return SSD1306_ERROR;
    }
    SSD1306->current_x = x;
    SSD1306->current_y = y;
    
    /* Calculate the 1D array index. (y / 8) selects the correct Page, multiplied by the width. */
    uint16_t index = x + ((y / 8) * WIDTH);
   
 
        if (color)
        {
            /* (y % 8) targets the exact vertical bit within the byte column. Bitwise OR turns it ON. */
            SSD1306->buffer[index] |= 1 << (y % 8);
        }
        else
        {
            /* Bitwise AND with the inverse mask turns the specific bit OFF. */
            SSD1306->buffer[index] &= ~(1 << (y % 8));
        }
        return SSD1306_OK;
    }
   

/**
 * @brief  Draws a single character onto the screen buffer at (x, y).
 * @details Accesses the font data array and iterates through its pixels.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  c The ASCII character to draw.
 * @param  x The starting X coordinate.
 * @param  y The starting Y coordinate.
 * @retval SSD1306_Status_t SSD1306_OK on success.
 */
SSD1306_Status_t SSD1306_Draw_Char(SSD1306_Typedef *SSD1306, char c, uint8_t x, uint8_t y)
{
    if (SSD1306 == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (x >= WIDTH || y >= HEIGHT)
    {
        return SSD1306_ERROR;
    }
    
    /* 
     * Outer Loop: Iterates over the height (i).
     * Why? Because the font arrays are mathematically defined as arrays of 16-bit words, 
     * where each word represents a single full horizontal row of pixels. 
     * We must decode the character row by row, from top to bottom.
     */
    for (int i = 0; i < SSD1306->Font->height; i++)
    {
        /* Retrieve the 16-bit horizontal row data for the given character. (c - 32) acts as the ASCII offset. */
        uint16_t data = SSD1306->Font->data[(c - 32) * SSD1306->Font->height + i];
        
        /*
         * Inner Loop: Iterates over the width (j).
         * We scan across the 16-bit word horizontally to read each pixel's ON/OFF status.
         */
        for (int j = 0; j < SSD1306->Font->width; j++)
        {
            /* 
             * Conditional logic: ((data << j) & 0x8000)
             * The font pixels are stored MSB-first (Most Significant Bit on the left).
             * We left-shift the data by 'j' to push the current pixel into the highest bit position (bit 15).
             * Then, we bitwise AND (&) with 0x8000 (which is 1000000000000000 in binary).
             * This explicitly isolates the 15th bit. If it is 1, the condition is true and we draw the pixel.
             */
            if ((data << j) & 0x8000)
            {
                if (SSD1306_Draw_Pixel(SSD1306, x + j, y + i, 1) != SSD1306_OK)
                {
                    return SSD1306_ERROR;
                }
            }
            else
            {
                if (SSD1306_Draw_Pixel(SSD1306, x + j, y + i, 0) != SSD1306_OK)
                {
                    return SSD1306_ERROR;
                }
            }
        }
    }

    return SSD1306_OK;
}

/**
 * @brief  Draws a null-terminated string to the screen buffer.
 * @details Automatically handles horizontal wrapping when approaching the right edge.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  str Pointer to the string character array.
 * @param  x Starting X coordinate.
 * @param  y Starting Y coordinate.
 * @retval SSD1306_Status_t SSD1306_OK on success.
 */
SSD1306_Status_t SSD1306_Draw_String(SSD1306_Typedef *SSD1306, char *str, uint8_t x, uint8_t y)
{
    while (*str)
    {
        SSD1306_Draw_Char(SSD1306, *str, x, y);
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

/**
 * @brief  Flushes the local RAM buffer to the SSD1306 hardware.
 * @details Uses the abstracted write_data function (DMA non-blocking).
 *          Implements a state machine to prevent nested transmission overlaps.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t SSD1306_OK if transmission started, SSD1306_BUSY if already transmitting.
 */
SSD1306_Status_t SSD1306_Refresh_Screen(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if(SSD1306_GlobalState == SSD1306_TRANSMITTING){
        return SSD1306_BUSY;
    }
    SSD1306_GlobalState = SSD1306_TRANSMITTING;
    
    if (SSD1306->write_data(SSD1306, SSD1306->buffer, HEIGHT * WIDTH / 8) != SSD1306_OK)
    {
        SSD1306_GlobalState = SSD1306_READY;
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Clears the local RAM buffer completely.
 * @details Fills the entire 1024 byte buffer with 0s using memset.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @retval SSD1306_Status_t SSD1306_OK on success.
 */
SSD1306_Status_t SSD1306_Clear_Screen(SSD1306_Typedef *SSD1306)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    memset(SSD1306->buffer, 0, HEIGHT * WIDTH / 8);
    return SSD1306_OK;
}

/**
 * @brief  Sets Segment Re-map hardware configuration (0xA0 / 0xA1).
 * @details Horizontally flips the display. Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  mode 0xA0 for normal mapping (Col 0 -> SEG0), 0xA1 for flip mapping (Col 127 -> SEG0).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_HorizontalFlip(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_CMD_SET_SEG_REMAP_FLIP && mode != SSD1306_CMD_SET_SEG_REMAP_NORMAL)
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

/**
 * @brief  Sets COM Output Scan Direction (0xC0 / 0xC8).
 * @details Vertically flips the display. Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  mode 0xC0 for normal mode, 0xC8 for remapped mode.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_VerticalFlip(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_CMD_SET_COM_SCAN_REMAPPED && mode != SSD1306_CMD_SET_COM_SCAN_NORMAL)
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

/**
 * @brief  Sets the Multiplex Ratio (0xA8).
 * @details Limits the actual hardware rows used by the display. Refer to Datasheet Page 31.
 *          For example, 32MUX means only the upper 32 rows are active.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  ratio The multiplex ratio (1 to 64). Factory default is 0x3F (64MUX).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_MultiplexRatio(SSD1306_Typedef *SSD1306, uint8_t ratio)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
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

/**
 * @brief  Sets the Display Offset (0xD3).
 * @details A double-byte command that shifts the display vertically by a specified number of rows.
 *          Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  offset The number of rows to shift (0 to 63).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_DisplayOffset(SSD1306_Typedef *SSD1306, uint8_t offset)
{
   if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (offset > 63)
    {
        return SSD1306_ERROR;
    }
    /*The conditional applied for this specific command
    because it should be sent multiple times dynamicly*/
    if (SSD1306_GlobalState == SSD1306_TRANSMITTING)
    {
        return SSD1306_BUSY;
    }
    SSD1306_GlobalState = SSD1306_TRANSMITTING;
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_OFFSET, offset};
    if (SSD1306->write_command_dma(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets COM Pins Hardware Configuration (0xDA).
 * @details Aligns the COM signal routing to your OLED panel's physical layout.
 *          Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  mode 0x02, 0x12, 0x22, or 0x32 configuring Sequential/Alternative and L/R remap.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_ComPinsConfig(SSD1306_Typedef *SSD1306, uint8_t mode)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (mode != SSD1306_COM_PINS_SEQ_NO_REMAP &&
        mode != SSD1306_COM_PINS_ALT_NO_REMAP &&
        mode != SSD1306_COM_PINS_SEQ_REMAP &&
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

/**
 * @brief  Sets the Display Start Line (0x40 to 0x7F).
 * @details Maps the display RAM start line register to COM0. Refer to Datasheet Page 31.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  line The RAM row to map (0 to 63).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_DisplayStartLine(SSD1306_Typedef *SSD1306, uint8_t line)
{
   if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_data == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (line > 63)
    {
        return SSD1306_ERROR;
    }
    /*Nedded here because this command can be used 
    to create scrolling effect*/
    if (SSD1306_GlobalState == SSD1306_TRANSMITTING)
    {
        return SSD1306_BUSY;
    }
    SSD1306_GlobalState = SSD1306_TRANSMITTING;
    uint8_t commands[] = {SSD1306_SET_DISPLAY_START_LINE_COMMAND(line)};
    if (SSD1306->write_command_dma(SSD1306, commands, 1) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}
/**
 * @brief  Sets Display Clock Divide Ratio and Oscillator Frequency (0xD5).
 * @details Configures the display clock divider and the oscillator frequency. 
 *          Refer to Datasheet Page 32.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  ratio Divide ratio from 0 to 15 (value + 1).
 * @param  freqency_multiplier Oscillator frequency from 0 to 15.
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_DivideRatioAndFreq(SSD1306_Typedef *SSD1306, uint8_t ratio, uint8_t freqency_multiplier)
{
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (ratio > 15 || freqency_multiplier > 15) {
        return SSD1306_ERROR;
    }
    uint8_t byte_command = (ratio | (freqency_multiplier << SSD1306_CLOCK_OSC_FREQ_POS));
    uint8_t commands[] = {SSD1306_CMD_SET_DISPLAY_CLOCK_DIV, byte_command};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}


    


/**
 * @brief  Interrupt callback triggered by successful DMA transmission.
 * @details Resets the global transmission state machine back to READY, unblocking
 *          the next call to SSD1306_Refresh_Screen.
 * @param  hi2c Pointer to the STM32 HAL I2C handle that finished transmitting.
 * @retval SSD1306_Status_t SSD1306_OK on success.
 */
SSD1306_Status_t SSD1306_Callback_TransferComplete(I2C_HandleTypeDef *hi2c){
    if (hi2c == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (hi2c != SSD1306_GlobalHandle->hi2c)
    {
        return SSD1306_ERROR;
    }
    if (SSD1306_GlobalState == SSD1306_TRANSMITTING)
    {
        SSD1306_GlobalState = SSD1306_READY;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets the Pre-charge Period (0xD9).
 * @details Configures the phase 1 and phase 2 periods of the pre-charge phase.
 *          Refer to Datasheet Page 32.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  phase1 Phase 1 period in DCLKs (1 to 15).
 * @param  phase2 Phase 2 period in DCLKs (1 to 15).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_PrechargePeriod(SSD1306_Typedef *SSD1306, uint8_t phase1, uint8_t phase2){
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (phase1 > 15 || phase2 > 15 || phase1 ==0 || phase2 == 0) {
        return SSD1306_ERROR;
}
    uint8_t byte_command = phase1 | (phase2 << SSD1306_PRECHARGE_PHASE2_POS);
    uint8_t commands[] = {SSD1306_CMD_SET_PRECHARGE_PERIOD, byte_command};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;
}

/**
 * @brief  Sets the VCOMH Deselect Level (0xDB).
 * @details Adjusts the VCOMH regulator output which affects the contrast and brightness.
 *          Refer to Datasheet Page 32.
 * @param  SSD1306 Pointer to the main SSD1306 handle structure.
 * @param  level The VCOMH deselect level (e.g., SSD1306_VCOMH_0_77_VCC).
 * @retval SSD1306_Status_t Status of the I2C transmission.
 */
SSD1306_Status_t SSD1306_Set_VCOMH(SSD1306_Typedef *SSD1306, uint8_t level){
    if (SSD1306 == NULL || SSD1306->hi2c == NULL || SSD1306->write_command == NULL)
    {
        return SSD1306_NULLPTR;
    }
    if (level != SSD1306_VCOMH_0_65_VCC && level != SSD1306_VCOMH_0_77_VCC && level != SSD1306_VCOMH_0_83_VCC) {
        return SSD1306_ERROR;
    }
    uint8_t commands[] = {SSD1306_CMD_SET_VCOMH_DESELECT, level};
    if (SSD1306->write_command(SSD1306, commands, 2) != SSD1306_OK)
    {
        return SSD1306_ERROR;
    }
    return SSD1306_OK;

}

