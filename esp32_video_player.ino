#include <TFT_eSPI.h>
#include <JPEGDEC.h>
#include <FS.h>
#include <LittleFS.h>

TFT_eSPI tft = TFT_eSPI();
JPEGDEC  jpeg;

// Frame is 128x160 (portrait), fills the whole screen in rotation 0
static const int X_OFF = 0;
static const int Y_OFF = 0;
static const uint32_t FRAME_MS = 40;   // ~25 fps

File      mjr;
uint32_t  frameCount = 0;
uint32_t  maxFrameSize = 0;
uint32_t *frameSizes = nullptr;
uint32_t  dataStart = 0;
uint8_t  *frameBuf = nullptr;

int jpegDraw(JPEGDRAW *p) {
  tft.pushImage(p->x + X_OFF, p->y + Y_OFF, p->iWidth, p->iHeight, p->pPixels);
  return 1;
}

static uint32_t rd32(File &f) {
  uint8_t b[4];
  f.read(b, 4);
  return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

void fatal(const char *msg) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setCursor(2, 2);
  tft.print(msg);
  Serial.println(msg);
  while (true) delay(1000);
}

void setup() {
  Serial.begin(115200);
  delay(200);

  tft.init();
  tft.setRotation(0);            // portrait 128x160
  tft.setSwapBytes(true);
  tft.fillScreen(TFT_BLACK);

  if (!LittleFS.begin(false)) fatal("LittleFS mount fail");

  mjr = LittleFS.open("/video.mjr", "r");
  if (!mjr) fatal("video.mjr missing");

  char magic[5] = {0};
  mjr.read((uint8_t *)magic, 4);
  if (strcmp(magic, "MJR1") != 0) fatal("bad magic");

  frameCount   = rd32(mjr);
  maxFrameSize = rd32(mjr);

  frameSizes = (uint32_t *)malloc(frameCount * sizeof(uint32_t));
  frameBuf   = (uint8_t *)malloc(maxFrameSize);
  if (!frameSizes || !frameBuf) fatal("OOM");

  for (uint32_t i = 0; i < frameCount; i++) frameSizes[i] = rd32(mjr);
  dataStart = mjr.position();

  Serial.printf("frames=%u max=%u dataStart=%u\n", frameCount, maxFrameSize, dataStart);
}

void loop() {
  mjr.seek(dataStart);
  for (uint32_t i = 0; i < frameCount; i++) {
    uint32_t now = millis();
    uint32_t sz = frameSizes[i];
    mjr.read(frameBuf, sz);

    if (jpeg.openRAM(frameBuf, sz, jpegDraw)) {
      jpeg.decode(0, 0, 0);
      jpeg.close();
    }

    uint32_t elapsed = millis() - now;
    if (elapsed < FRAME_MS) delay(FRAME_MS - elapsed);
  }
}
