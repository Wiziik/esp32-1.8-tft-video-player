// ===== TFT_eSPI config for ESP32 DevKitC + ST7735 1.8" (red board, 128x160 v1.1) =====
#define USER_SETUP_INFO "ESP32_ST7735_128x160"

#define ST7735_DRIVER

#define TFT_WIDTH  128
#define TFT_HEIGHT 160

// ---- Panel variant: if colours/offset look wrong, switch this line ----
//   colours inverted (negative)   -> try ST7735_REDTAB or add TFT_INVERSION_ON/OFF
//   image shifted / coloured edge -> ST7735_GREENTAB (or GREENTAB128)
#define ST7735_BLACKTAB

// ---- Wiring to the AZ-Delivery ESP32-WROOM-32 ----
#define TFT_MISO -1
#define TFT_MOSI 23
#define TFT_SCLK 18
#define TFT_CS    5
#define TFT_DC    2
#define TFT_RST   4

#define LOAD_GLCD

#define SPI_FREQUENCY 27000000
