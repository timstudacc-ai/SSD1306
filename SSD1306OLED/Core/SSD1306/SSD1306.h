#ifndef _SSD1306H_
#define _SSD1306H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "main.h"


/* SSD1306 Register Memory Map */

/* I2C Control Bytes */
#define SSD1306_SEND_COMMAND                 (0x00U)   /* Control byte for sending commands */
#define SSD1306_SEND_DATA                    (0x40U)   /* Control byte for sending data */

/* 1. Fundamental Commands */
#define SSD1306_CMD_SET_CONTRAST             (0x81U)   /* Set Contrast Control */
#define SSD1306_CMD_ENTIRE_DISPLAY_RESUME    (0xA4U)   /* Resume to RAM content display */
#define SSD1306_CMD_ENTIRE_DISPLAY_ON        (0xA5U)   /* Entire display ON (Output ignores RAM) */
#define SSD1306_CMD_SET_NORMAL_DISPLAY       (0xA6U)   /* Normal display */
#define SSD1306_CMD_SET_INVERSE_DISPLAY      (0xA7U)   /* Inverse display */
#define SSD1306_CMD_SET_DISPLAY_OFF          (0xAEU)   /* Display OFF (Sleep mode) */
#define SSD1306_CMD_SET_DISPLAY_ON           (0xAFU)   /* Display ON in normal mode */

/* 2. Addressing Setting Commands */
#define SSD1306_CMD_SET_LOWER_COL_START      (0x00U)   /* Set Lower Column Start Address (0x00 - 0x0F) */
#define SSD1306_CMD_SET_HIGHER_COL_START     (0x10U)   /* Set Higher Column Start Address (0x10 - 0x1F) */
#define SSD1306_CMD_SET_MEM_ADDR_MODE        (0x20U)   /* Set Memory Addressing Mode */
#define SSD1306_CMD_SET_COL_ADDR             (0x21U)   /* Set Column Address */
#define SSD1306_CMD_SET_PAGE_ADDR            (0x22U)   /* Set Page Address */
#define SSD1306_CMD_SET_PAGE_START           (0xB0U)   /* Set Page Start Address for Page Mode (0xB0 - 0xB7) */

/* 3. Hardware Configuration Commands */
#define SSD1306_CMD_SET_DISPLAY_START_LINE   (0x40U)   /* Set Display Start Line (0x40 - 0x7F) */
#define SSD1306_CMD_SET_SEG_REMAP_NORMAL     (0xA0U)   /* Set Segment Re-map: Column 0 to SEG0 */
#define SSD1306_CMD_SET_SEG_REMAP_FLIP       (0xA1U)   /* Set Segment Re-map: Column 127 to SEG0 */
#define SSD1306_CMD_SET_MUX_RATIO            (0xA8U)   /* Set Multiplex Ratio */
#define SSD1306_CMD_SET_COM_SCAN_NORMAL      (0xC0U)   /* Set COM Output Scan Direction: Normal */
#define SSD1306_CMD_SET_COM_SCAN_REMAPPED    (0xC8U)   /* Set COM Output Scan Direction: Remapped */
#define SSD1306_CMD_SET_DISPLAY_OFFSET       (0xD3U)   /* Set Display Offset */
#define SSD1306_CMD_SET_COM_PINS_CONFIG      (0xDAU)   /* Set COM Pins Hardware Configuration */

/* 4. Timing & Driving Scheme Setting Commands */
#define SSD1306_CMD_SET_DISPLAY_CLOCK_DIV    (0xD5U)   /* Set Display Clock Divide Ratio/Oscillator Freq */
#define SSD1306_CMD_SET_PRECHARGE_PERIOD     (0xD9U)   /* Set Pre-charge Period */
#define SSD1306_CMD_SET_VCOMH_DESELECT       (0xDBU)   /* Set VCOMH Deselect Level */
#define SSD1306_CMD_NOP                      (0xE3U)   /* NOP Command */

/* 5. Hardware Scrolling Commands */
#define SSD1306_CMD_HORIZ_SCROLL_RIGHT       (0x26U)   /* Continuous Horizontal Scroll Right */
#define SSD1306_CMD_HORIZ_SCROLL_LEFT        (0x27U)   /* Continuous Horizontal Scroll Left */
#define SSD1306_CMD_VERT_HORIZ_SCROLL_RIGHT  (0x29U)   /* Continuous Vertical and Horizontal Scroll Right */
#define SSD1306_CMD_VERT_HORIZ_SCROLL_LEFT   (0x2AU)   /* Continuous Vertical and Horizontal Scroll Left */
#define SSD1306_CMD_DEACTIVATE_SCROLL        (0x2EU)   /* Deactivate Scroll */
#define SSD1306_CMD_ACTIVATE_SCROLL          (0x2FU)   /* Activate Scroll */
#define SSD1306_CMD_SET_VERT_SCROLL_AREA     (0xA3U)   /* Set Vertical Scroll Area */

/* 6. Charge Pump Command */
#define SSD1306_CMD_CHARGE_PUMP              (0x8DU)   /* Charge Pump Setting */


/* Magic Numbers */
#define SSD1306_CONTRAST_DEFAULT             (0x7FU)   /* Factory reset default contrast */
#define SSD1306_COL_ADDR_MIN                 (0x00U)   /* Minimum start column */
#define SSD1306_COL_ADDR_MAX                 (0x7FU)   /* Maximum end column (127d) */
#define SSD1306_PAGE_ADDR_MIN                (0x00U)   /* Minimum start page */
#define SSD1306_PAGE_ADDR_MAX                (0x07U)   /* Maximum end page (7d) */

/* Start line macro*/
#define SSD1306_SET_DISPLAY_START_LINE_COMMAND(LINE) (0x40U | (LINE))



/* Memory Addressing Mode Register (0x20) Bit Definitions */
#define SSD1306_MEM_ADDR_MODE_POS            (0U)      /* Position of addressing mode bits */
#define SSD1306_MEM_ADDR_MODE_MSK            (0x03U)   /* Mask for addressing mode (bits 1:0) */

/* Memory Addressing Mode Values for Mode - Shifted to bits 1:0 */
#define SSD1306_ADDR_MODE_HORIZ              (0x00U << 0U) /* Horizontal Addressing Mode */
#define SSD1306_ADDR_MODE_VERT               (0x01U << 0U) /* Vertical Addressing Mode */
#define SSD1306_ADDR_MODE_PAGE               (0x02U << 0U) /* Page Addressing Mode (Reset default) */


/* Multiplex Ratio Register (0xA8) Bit Definitions */
#define SSD1306_MUX_RATIO_POS                (0U)      /* Position of multiplex ratio */
#define SSD1306_MUX_RATIO_MSK                (0x3FU)   /* Mask for multiplex ratio (bits 5:0) */

/* Multiplex Ratio Values for Ratio - Shifted to bits 5:0 */
#define SSD1306_MUX_RATIO_64                 (0x3FU << 0U) /* 64MUX (Reset default) */


/* Display Offset Register (0xD3) Bit Definitions */
#define SSD1306_DISP_OFFSET_POS              (0U)      /* Position of display offset */
#define SSD1306_DISP_OFFSET_MSK              (0x3FU)   /* Mask for display offset (bits 5:0) */


/* COM Pins Hardware Configuration Register (0xDA) Bit Definitions */
#define SSD1306_COM_PINS_CONF_POS            (4U)      /* Position of Alternative/Sequential COM */
#define SSD1306_COM_PINS_CONF_MSK            (0x10U)   /* Mask for Alternative/Sequential COM */
#define SSD1306_COM_PINS_REMAP_POS           (5U)      /* Position of Left/Right remap */
#define SSD1306_COM_PINS_REMAP_MSK           (0x20U)   /* Mask for Left/Right remap */

/* COM Pins Hardware Configuration Values for Configuration - Shifted to bits 7:0 */
#define SSD1306_COM_PINS_SEQ_NO_REMAP        (0x02U << 0U) /* Sequential COM, Disable L/R remap */
#define SSD1306_COM_PINS_ALT_NO_REMAP        (0x12U << 0U) /* Alternative COM, Disable L/R remap (Reset default) */
#define SSD1306_COM_PINS_SEQ_REMAP           (0x22U << 0U) /* Sequential COM, Enable L/R remap */
#define SSD1306_COM_PINS_ALT_REMAP           (0x32U << 0U) /* Alternative COM, Enable L/R remap */


/* Display Clock Divide Ratio/Oscillator Frequency Register (0xD5) Bit Definitions */
#define SSD1306_CLOCK_DIV_RATIO_POS          (0U)      /* Position of divide ratio */
#define SSD1306_CLOCK_DIV_RATIO_MSK          (0x0FU)   /* Mask for divide ratio */
#define SSD1306_CLOCK_OSC_FREQ_POS           (4U)      /* Position of oscillator frequency */
#define SSD1306_CLOCK_OSC_FREQ_MSK           (0xF0U)   /* Mask for oscillator frequency */

/* Display Clock Divide Ratio/Oscillator Frequency Values for Freq - Shifted to bits 7:0 */
#define SSD1306_CLOCK_DEFAULT                (0x80U << 0U) /* Divide ratio = 1, Osc Freq = Level 8 (Reset default) */


/* Pre-charge Period Register (0xD9) Bit Definitions */
#define SSD1306_PRECHARGE_PHASE1_POS         (0U)      /* Position of Phase 1 */
#define SSD1306_PRECHARGE_PHASE1_MSK         (0x0FU)   /* Mask for Phase 1 */
#define SSD1306_PRECHARGE_PHASE2_POS         (4U)      /* Position of Phase 2 */
#define SSD1306_PRECHARGE_PHASE2_MSK         (0xF0U)   /* Mask for Phase 2 */

/* Pre-charge Period Values for Period - Shifted to bits 7:0 */
#define SSD1306_PRECHARGE_DEFAULT            (0x22U << 0U) /* Phase 1 = 2 DCLKs, Phase 2 = 2 DCLKs (Reset default) */


/* VCOMH Deselect Level Register (0xDB) Bit Definitions */
#define SSD1306_VCOMH_DESELECT_POS           (4U)      /* Position of VCOMH deselect level */
#define SSD1306_VCOMH_DESELECT_MSK           (0x70U)   /* Mask for VCOMH deselect level */

/* VCOMH Deselect Level Values for Level - Shifted to bits 6:4 */
#define SSD1306_VCOMH_0_65_VCC               (0x00U << 4U) /* ~ 0.65 x VCC */
#define SSD1306_VCOMH_0_77_VCC               (0x02U << 4U) /* ~ 0.77 x VCC (Reset default) */
#define SSD1306_VCOMH_0_83_VCC               (0x03U << 4U) /* ~ 0.83 x VCC */


/* Scroll Setup Frame Frequency Bit Definitions */
#define SSD1306_SCROLL_FREQ_POS              (0U)      /* Position of frame frequency */
#define SSD1306_SCROLL_FREQ_MSK              (0x07U)   /* Mask for frame frequency */

/* Scroll Setup Frame Frequency Values for Freq - Shifted to bits 2:0 */
#define SSD1306_SCROLL_FREQ_5_FRAMES         (0x00U << 0U) /* 5 frames interval */
#define SSD1306_SCROLL_FREQ_2_FRAMES         (0x07U << 0U) /* 2 frames interval */


/* Charge Pump Setting Register (0x8D) Bit Definitions */
#define SSD1306_CHARGE_PUMP_EN_POS           (2U)      /* Position of enable bit */
#define SSD1306_CHARGE_PUMP_EN_MSK           (0x04U)   /* Mask for enable bit */

/* Charge Pump Setting Values for Enable - Shifted to bits 7:0 */
#define SSD1306_CHARGE_PUMP_DISABLE          (0x10U << 0U) /* Disable charge pump (Reset default) */
#define SSD1306_CHARGE_PUMP_ENABLE           (0x14U << 0U) /* Enable charge pump */

#define SSD1306_I2C_ADDRESS                  (0x3CU << 1)   /* Default I2C address for SSD1306 OLED display (shifted by 1 for STM32 HAL) */

#define WIDTH 128U
#define HEIGHT 64U





typedef enum {
    SSD1306_OK = 0,
    SSD1306_ERROR = 1,
    SSD1306_BUSY = 2,
    SSD1306_TIMEOUT = 3,
    SSD1306_NULLPTR = 4,
} SSD1306_Status_t;

/* Forward declare structs to prevent circular dependencies */
typedef struct SSD1306_Typedef SSD1306_Typedef;
typedef struct FontDef FontDef;

/* Define the function pointer type */
typedef SSD1306_Status_t (*SSD1306_WriteCommand)(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len);
typedef SSD1306_Status_t (*SSD1306_WriteCommandDMA)(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len);
typedef SSD1306_Status_t (*SSD1306_WriteData)(SSD1306_Typedef *SSD1306, uint8_t* data, uint16_t len);
typedef enum {
    SSD1306_None,
    SSD1306_Inversed,
    SSD1306_NotInverted,
    SSD1306_ISON,
    SSD1306_ISOFF,
    SSD1306_Horizontal_adressing,
    SSD1306_Vertical_adressing,
    SSD1306_Page_adressing,


} SSD1306_Configuration;

typedef enum{
    SSD1306_TRANSMITTING,
    SSD1306_READY,
} SSD1306_State;


/* Now define the struct containing the function pointer */
struct SSD1306_Typedef {
    I2C_HandleTypeDef *hi2c; 
    FontDef *Font;
    uint8_t buffer[HEIGHT * WIDTH / 8];
    uint8_t i2c_address; 
    SSD1306_WriteCommand write_command;
    SSD1306_WriteCommandDMA write_command_dma;
    SSD1306_WriteData write_data;
    uint8_t current_x;
    uint8_t current_y;
    uint8_t inverted;
    uint8_t contrast;
    uint8_t mode;
    uint8_t frequency;
    uint8_t divide_ratio;
    uint8_t phase1;
    uint8_t phase2;
    uint8_t VCOMH;
    
};


SSD1306_Status_t SSD1306_Init_Driver(SSD1306_Typedef *SSD1306, I2C_HandleTypeDef *hi2c, uint8_t i2c_address);


SSD1306_Status_t SSD1306_Set_DisplayON(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Set_DisplayOFF(SSD1306_Typedef *SSD1306);


SSD1306_Status_t SSD1306_Set_Contrast(SSD1306_Typedef *SSD1306, uint8_t contrast);

SSD1306_Status_t SSD1306_Set_EntireDisplayON(SSD1306_Typedef *SSD1306);


SSD1306_Status_t SSD1306_Set_InverseDisplay(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Set_NormalDisplay(SSD1306_Typedef *SSD1306); 

SSD1306_Status_t SSD1306_Set_EntireDisplayResume(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Set_AddressingMode(SSD1306_Typedef *SSD1306, uint8_t mode);

SSD1306_Status_t SSD1306_Set_ColumnAddress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end);


SSD1306_Status_t SSD1306_Set_PageAddress(SSD1306_Typedef *SSD1306, uint8_t start, uint8_t end);

SSD1306_Status_t SSD1306_Set_ChargePump(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Draw_Pixel(SSD1306_Typedef *SSD1306, uint8_t x, uint8_t y, uint8_t color);

SSD1306_Status_t SSD1306_Draw_Char(SSD1306_Typedef *SSD1306, char c, uint8_t x, uint8_t y);

SSD1306_Status_t SSD1306_Draw_String(SSD1306_Typedef *SSD1306, char *str, uint8_t x, uint8_t y);

SSD1306_Status_t SSD1306_Refresh_Screen(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Clear_Screen(SSD1306_Typedef *SSD1306);

SSD1306_Status_t SSD1306_Set_HorizontalFlip(SSD1306_Typedef *SSD1306, uint8_t mode);

SSD1306_Status_t SSD1306_Set_VerticalFlip(SSD1306_Typedef *SSD1306, uint8_t mode);

SSD1306_Status_t SSD1306_Set_MultiplexRatio(SSD1306_Typedef *SSD1306, uint8_t ratio);

SSD1306_Status_t SSD1306_Set_DisplayOffset(SSD1306_Typedef *SSD1306, uint8_t offset);


SSD1306_Status_t SSD1306_Set_DisplayStartLine(SSD1306_Typedef *SSD1306, uint8_t line);

SSD1306_Status_t SSD1306_Set_ComPinsConfig(SSD1306_Typedef *SSD1306, uint8_t mode);

SSD1306_Status_t SSD1306_Callback_TransferComplete(I2C_HandleTypeDef  *hi2c);

SSD1306_Status_t SSD1306_Set_DivideRatioAndFreq(SSD1306_Typedef *SSD1306, uint8_t ration, uint8_t freq);

SSD1306_Status_t SSD1306_Set_PrechargePeriod(SSD1306_Typedef *SSD1306, uint8_t phase1, uint8_t phase2);

SSD1306_Status_t SSD1306_Set_VCOMH(SSD1306_Typedef *SSD1306, uint8_t level);





















#ifdef __cplusplus
}
#endif

#endif /* _SSD1306H_ */
