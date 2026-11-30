
// boards/gmt147-custom/interface.cpp
// Плата: GMT147 + ESP32-S3 N16R8
// Дисплей: ST7789 172x320
// Кнопки: GPIO 4 (Btn1), GPIO 5 (Btn2)
// CC1101: SCK=13, MISO=11, MOSI=12, CS=10, GDO0=9

#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"

// -------- Кнопки --------
#define BTN_1_PIN 4
#define BTN_2_PIN 5

static DeviceButtons buttonsCfg() {
    DeviceButtons cfg;
    cfg.btn1 = BTN_1_PIN;
    cfg.btn2 = BTN_2_PIN;
    cfg.pullup = true;
    cfg.activeHigh = false;
    return cfg;
}

// -------- GPIO init --------
void _setup_gpio() {
    // CC1101 (порядок: sck, miso, mosi, cs, gdo0, gdo2)
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)13,
        (gpio_num_t)11,
        (gpio_num_t)12,
        (gpio_num_t)10,
        (gpio_num_t)9,
        GPIO_NUM_NC
    };
    bruceConfigPins.rfModule = CC1101_SPI_MODULE;

    hal_buttons_init_2(buttonsCfg(), 600);
}

void _pre_storage_gpio() {}
void _post_setup_gpio() {}
void _late_setup_gpio() {}

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    hal_buttons_poll_2();
}
