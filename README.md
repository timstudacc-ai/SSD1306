# SSD1306 STM32 Bare-Metal Driver

![Build](https://img.shields.io/badge/Build-CMake-orange)
![MCU](https://img.shields.io/badge/MCU-STM32F411CEU6-blue)
![Framework](https://img.shields.io/badge/Framework-STM32CubeHAL-green)
![Protocol](https://img.shields.io/badge/Protocol-I2C-purple)

## 1. Project Overview
This repository provides a highly optimized, non-blocking, bare-metal C driver for the SSD1306 OLED display controller. It is designed specifically for STM32 microcontrollers utilizing the STM32CubeHAL framework. The objective of this project is to implement a robust, MISRA C compliant, and DMA-driven display interface that seamlessly integrates into super-loop architectures without blocking the main CPU execution.

**Main Features:** 
- **Non-blocking Architecture:** Utilizes Direct Memory Access (DMA) and hardware state machines for fast frame buffer transfers without CPU stalling.
- **Hardware Agnostic API:** Easily portable to other STM32 families by simply swapping the hardware I2C configuration parameters.
- **Text Rendering Engine:** Built-in support for variable width font rendering directly to the local RAM buffer.
 
## 2. Production Architecture Overview

```mermaid
graph TD
    %% Define Nodes and Subgraphs
    subgraph HW [1. Hardware Layer]
        SSD1306_OLED[SSD1306 OLED]
        I2C_Bus[I2C Bus]
    end

    subgraph COMM [2. Communication Layer]
        I2C_Driver["SSD1306I2C.c (HAL I2C DMA)"]
    end

    subgraph DEV [3. Device Layer]
        Core_Logic["SSD1306.c (Core Driver)"]
        State_Machine["Transmission State Machine"]
        Font_Engine["fonts.c (Text Renderer)"]
    end

    subgraph APP [4. Application Layer]
        Main_Loop["main.c (Super Loop)"]
    end

    %% Define Relationships Outside Subgraphs
    SSD1306_OLED --- I2C_Bus
    I2C_Driver --- I2C_Bus
    Core_Logic --> State_Machine
    Core_Logic --> I2C_Driver
    Core_Logic --> Font_Engine
    Main_Loop --> Core_Logic
```

## 3. Layer Overview

### 1. Hardware Layer
Represents the physical SSD1306 OLED panel and its connection to the STM32 microcontroller via the I2C peripheral bus.

### 2. Communication Layer
Acts as the Hardware Abstraction Layer (HAL) wrapper (`SSD1306I2C.c`). This layer is responsible for executing the physical data transfers using STM32CubeHAL functions (Blocking or DMA). It translates standard read/write requests from the core driver into peripheral-specific operations.

### 3. Device Layer
Contains the core business logic (`SSD1306.c`), register definitions, frame buffering, and the text rendering engine (`fonts.c`). This layer manages the display's internal state machine, buffers pixel data, and renders characters. It is completely isolated from direct hardware dependencies.

### 4. Application Layer
The user's super-loop task (`main.c`) that triggers frame updates, handles hardware timers, and queues new text to be displayed asynchronously.

## 4. Hardware Configuration Guide

| Peripheral | Parameter | Required Configuration |
| :--- | :--- | :--- |
| **I2C** | Speed (SCL Frequency) | Fast Mode (400 kHz) |
| **I2C** | Device Address | `0x78` (8-bit shifted, `0x3C` 7-bit) |
| **I2C** | Pull-up Resistors | External 4.7kΩ - 10kΩ on SDA and SCL |
| **I2C** | DMA | I2C_TX enabled, Normal |
| **NVIC** | Interrupts | I2C Event and Error Interrupts MUST be enabled |
| **TIMER** | Prescaler | 119 |
| **TIMER** | Counter period | 9999 |
| **TIMER** | Counter mode | UP |
| **TIMER** | Autoreload | Enabled |

![NOTE]
> Timer configuration is unneccesary for driver to work
> The are only neccesary if you want automatic refresh rate
> of 60Hz


## 5. Build Instructions

This project is generated using STM32CubeMX and built using CMake. 

```bash
# 1. Clone the repository
git clone <your_repository_url>
cd SSD1306OLED

# 2. Generate the build system files
cmake --preset Debug

# 3. Compile the project
cmake --build --preset Debug
```

## 6. API Integration Example

Here is a minimal example of how to safely integrate the SSD1306 driver using the I2C DMA interface and hardware timers:

```c
#include "SSD1306.h"
#include "fonts.h"

/* Define the interface structure globally */
SSD1306_Typedef SSD1306;
extern I2C_HandleTypeDef hi2c2;
extern TIM_HandleTypeDef htim4;

int main(void) {
    /* Initialize HAL and Peripherals */
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_I2C2_Init();
    MX_TIM4_Init();



    /* Bind hardware interfaces first */
    if (SSD1306_Init_Driver(&SSD1306, &hi2c2, SSD1306_I2C_ADDRESS) != SSD1306_OK) {
        Error_Handler();
    }

    /* --- Initialization Sequence from Datasheet --- */
    SSD1306_Set_MultiplexRatio(&SSD1306, SSD1306_MUX_RATIO_64);
    
    /* DMA commands must be polled during boot to prevent BUSY errors */
    while(SSD1306_Set_DisplayOffset(&SSD1306, 0) == SSD1306_BUSY);
    while(SSD1306_Set_DisplayStartLine(&SSD1306, 0) == SSD1306_BUSY);
    
    SSD1306_Set_HorizontalFlip(&SSD1306, SSD1306_CMD_SET_SEG_REMAP_NORMAL);
    SSD1306_Set_VerticalFlip(&SSD1306, SSD1306_CMD_SET_COM_SCAN_NORMAL);
    SSD1306_Set_ComPinsConfig(&SSD1306, SSD1306_COM_PINS_ALT_NO_REMAP);
    SSD1306_Set_Contrast(&SSD1306, SSD1306_CONTRAST_DEFAULT);
    SSD1306_Set_EntireDisplayResume(&SSD1306);
    SSD1306_Set_NormalDisplay(&SSD1306);
    SSD1306_Set_DivideRatioAndFreq(&SSD1306, 0, 8);
    SSD1306_Set_PrechargePeriod(&SSD1306, 2, 2);
    SSD1306_Set_VCOMH(&SSD1306, SSD1306_VCOMH_0_77_VCC);
    SSD1306_Set_ChargePump(&SSD1306);
    SSD1306_Set_DisplayON(&SSD1306);

    /* --- Driver Level Setup --- */
    SSD1306_Set_AddressingMode(&SSD1306, SSD1306_ADDR_MODE_HORIZ);
    SSD1306_Set_ColumnAddress(&SSD1306, 0, 127);
    SSD1306_Set_PageAddress(&SSD1306, 0, 7);
    
    SSD1306_Font11x18Init(&SSD1306, &Font_7x10);

    /* Start the hardware timer for automatic frame refreshing */
    HAL_TIM_Base_Start_IT(&htim4);

    uint32_t last_tick = 0;
    uint8_t counter = 0;

    while (1) {
        /* Non-blocking 100ms animation frame */
        if (HAL_GetTick() - last_tick > 100) {
            last_tick = HAL_GetTick();
            
            /* Wipe the local RAM buffer clean */
            SSD1306_Clear_Screen(&SSD1306);
            
            if (counter < 64) {
                /* Render text into the local RAM buffer */
                SSD1306_Draw_String(&SSD1306, "Hello World!", 0, counter);
                
                /* Flush the buffer to the hardware via non-blocking DMA */
                SSD1306_Refresh_Screen(&SSD1306);
                counter++;
            } else {
                counter = 0;
            }
        }
        
        /* Other application tasks can run here without being blocked */
    }
}
```
