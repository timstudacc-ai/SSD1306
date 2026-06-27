#ifndef _FONTS_H_
#define _FONTS_H_

#include <stdint.h>
#include "SSD1306.h"

typedef struct FontDef {
    const uint8_t *data;
    uint8_t width;
    uint8_t height;
} FontDef;



SSD1306_Status_t SSD1306_Font5x8Init(SSD1306_Typedef *SSD1306, FontDef *font);




#endif /* _FONTS_H_ */