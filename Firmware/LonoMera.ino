#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"
#include "USB.h"
#include "USBMSC.h"
#include "ff.h"
#include <Adafruit_NeoPixel.h>

// U6 (XIAO ESP32-S3 Plus) Pin Mapping
#define BTN_PIN         1   // D0  (GPIO1)
#define CAM_PIN_Y3      2   // D1  (GPIO2)
#define CAM_PIN_Y2      3   // D2  (GPIO3)
#define CAM_PIN_Y5      4   // D3  (GPIO4)
#define CAM_PIN_Y4      5   // D4  (GPIO5)
#define CAM_PIN_Y6      6   // D5  (GPIO6)
#define CAM_PIN_Y7      43  // D6  (GPIO43)
#define CAM_PIN_Y8      44  // D7  (GPIO44)
#define SD_PIN_D0       7   // D8  (GPIO7 - MISO)
#define SD_PIN_CLK      8   // D9  (GPIO8 - SCK)
#define MODE_PIN        9   // D10 (GPIO9 - VBUS Sense)
#define LED_PIN         10  // D11 (GPIO10)
#define CAM_PIN_VSYNC   11  // D12 (GPIO11)
#define CAM_PIN_HREF    12  // D13 (GPIO12)
#define CAM_PIN_PCLK    13  // D14 (GPIO13)
#define CAM_PIN_XCLK    38  // D15 (GPIO38)
#define CAM_PIN_Y9      39  // D16 (GPIO39)
#define SD_PIN_CMD      40  // D17 (GPIO40 - MOSI)
#define CAM_PIN_SIOC    41  // D18 (GPIO41 - SCL)
#define CAM_PIN_SIOD    42  // D19 (GPIO42 - SDA)

Adafruit_NeoPixel pixel(1, LED_PIN, NEO_GRB + NEO_KHZ800);
USBMSC msc;
FATFS* fs_ptr = nullptr;
bool isUsbMode = false;
uint32_t photoIndex = 1;

void setLed(uint8_t r, uint8_t g, uint8_t b) {
  pixel.setPixelColor(0, pixel.Color(r, g, b));
  pixel.show();
}

static int32_t onWrite(uint32_t lba, uint32_t offset, uint8_t* buffer, uint32_t bufsize) {
  uint32_t count = bufsize / 512;
  return (disk_write(0, buffer, lba, count) == RES_OK) ? bufsize : -1;
}

static int32_t onRead(uint32_t lba, uint32_t offset, void* buffer, uint32_t bufsize) {
  uint32_t count = bufsize / 512;
  return (disk_read(0, (BYTE*)buffer, lba, count) == RES_OK) ? bufsize : -1;
}

static bool onStartStop(uint8_t power_condition, bool start, bool load_eject) {
  return true;
}

bool initSD() {
  SD_MMC.setPins(SD_PIN_CLK, SD_PIN_CMD, SD_PIN_D0);
  if (!SD_MMC.begin("/sdcard", true, false, 20000)) {
    return false;
  }
  return true;
}

void startUsbDriveMode() {
  isUsbMode = true;
  setLed(35, 0, 50); // Purple = USB Pen Drive Mode

  uint32_t sectorCount = SD_MMC.cardSize() / 512;
  msc.vendorID("KODAK");
  msc.productID("CHARMERA");
  msc.productRev("1.0");
  msc.onRead(onRead);
  msc.onWrite(onWrite);
  msc.onStartStop(onStartStop);
  msc.mediaPresent(true);
  msc.begin(sectorCount, 512);
  USB.begin();
}

bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = CAM_PIN_Y2;
  config.pin_d1 = CAM_PIN_Y3;
  config.pin_d2 = CAM_PIN_Y4;
  config.pin_d3 = CAM_PIN_Y5;
  config.pin_d4 = CAM_PIN_Y6;
  config.pin_d5 = CAM_PIN_Y7;
  config.pin_d6 = CAM_PIN_Y8;
  config.pin_d7 = CAM_PIN_Y9;
  config.pin_xclk = CAM_PIN_XCLK;
  config.pin_pclk = CAM_PIN_PCLK;
  config.pin_vsync = CAM_PIN_VSYNC;
  config.pin_href = CAM_PIN_HREF;
  config.pin_sccb_sda = CAM_PIN_SIOD;
  config.pin_sccb_scl = CAM_PIN_SIOC;
  config.pin_pwdn = -1;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_UXGA; // 1600x1200 (2MP)
  config.jpeg_quality = 10;
  config.fb_count = 2;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;

  if (esp_camera_init(&config) != ESP_OK) {
    return false;
  }

  // Retro Charmera warm color tuning
  sensor_t* s = esp_camera_sensor_get();
  s->set_saturation(s, 1);
  s->set_contrast(s, 1);
  return true;
}

void findNextPhotoIndex() {
  if (!SD_MMC.exists("/DCIM")) {
    SD_MMC.mkdir("/DCIM");
  }
  char path[32];
  while (photoIndex < 9999) {
    snprintf(path, sizeof(path), "/DCIM/IMG_%04lu.JPG", photoIndex);
    if (!SD_MMC.exists(path)) break;
    photoIndex++;
  }
}

void capturePhoto() {
  setLed(60, 60, 60); // White flash indicator
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    setLed(50, 0, 0);
    delay(500);
    setLed(0, 40, 0);
    return;
  }

  char path[32];
  snprintf(path, sizeof(path), "/DCIM/IMG_%04lu.JPG", photoIndex++);
  File file = SD_MMC.open(path, FILE_WRITE);
  if (file) {
    file.write(fb->buf, fb->len);
    file.close();
  }
  esp_camera_fb_return(fb);
  delay(120);
  setLed(0, 40, 0); // Back to ready green
}

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(MODE_PIN, INPUT);
  pixel.begin();
  pixel.setBrightness(40);

  if (!initSD()) {
    while (true) {
      setLed(50, 0, 0); // Blinking Red = SD Card Error
      delay(300);
      setLed(0, 0, 0);
      delay(300);
    }
  }

  // Check if plugged into PC via VBUS divider
  if (digitalRead(MODE_PIN) == HIGH) {
    startUsbDriveMode();
    return;
  }

  if (!initCamera()) {
    while (true) {
      setLed(50, 25, 0); // Blinking Orange = Camera Error
      delay(300);
      setLed(0, 0, 0);
      delay(300);
    }
  }

  findNextPhotoIndex();
  setLed(0, 40, 0); // Solid Green = Ready to Shoot
}

void loop() {
  // Hot-plug detection: switch to USB drive mode if PC is connected mid-session
  if (!isUsbMode && digitalRead(MODE_PIN) == HIGH) {
    esp_camera_deinit();
    startUsbDriveMode();
  }

  if (isUsbMode) {
    delay(100);
    return;
  }

  // Active-low shutter button with debounce
  if (digitalRead(BTN_PIN) == LOW) {
    delay(30);
    if (digitalRead(BTN_PIN) == LOW) {
      capturePhoto();
      while (digitalRead(BTN_PIN) == LOW) {
        delay(10);
      }
    }
  }
}
