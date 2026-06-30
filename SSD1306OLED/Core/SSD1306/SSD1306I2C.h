#ifndef _SSD1306S2CH_
#define _SSD1306S2CH_

#ifdef __cplusplus
extern "C" {
#endif



#include "SSD1306.h"

SSD1306_Status_t SSD1306_write_command(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len);

SSD1306_Status_t SSD1306_write_commandDMA(SSD1306_Typedef *SSD1306, uint8_t* commands, uint8_t len);


SSD1306_Status_t SSD1306_write_data(SSD1306_Typedef *SSD1306, uint8_t* data, uint16_t len);


#endif /* _SSD1306S2CH_ */