// boards/gmt147-custom/interface.cpp
// Плата: ESP32-S3-N16R8 + GMT147SPI 172x320
// Кнопки:
//   GPIO 5 → Вправо (короткое) / Выбор (долгое)
//   GPIO 4 → Влево  (короткое) / Назад  (долгое)
// CC1101:
//   SCK=13, MISO=11, MOSI=12, CS=10, GDO0=9, GDO2=NC

#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"

// -------- Кнопки --------
// Btn1 = Next + Select
// Btn2 = Prev + Esc
#define BTN_1_PIN 5   // Вправо / Выбор
#define BTN_2_PIN 4   // Влево  / Назад

static DeviceButtons buttonsCfg() {
    DeviceButtons cfg;
    cfg.btn1 = BTN_1_PIN;
    cfg.btn2 = BTN_2_PIN;
    cfg.pullup = true;       // кнопки на GND
    cfg.activeHigh = false;
    return cfg;
}

// -------- GPIO init --------
void _setup_gpio() {
    // CC1101 (порядок: sck, miso, mosi, cs, gdo0, gdo2)
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)13,   // SCK
        (gpio_num_t)11,   // MISO
        (gpio_num_t)12,   // MOSI
        (gpio_num_t)10,   // CS
        (gpio_num_t)9,    // GDO0
        GPIO_NUM_NC       // GDO2
    };
    bruceConfigPins.rfModule = CC1101_SPI_MODULE;

    // Инициализация двух кнопок (длинное нажатие = 600 мс)
    hal_buttons_init_2(buttonsCfg(), 600);
}

void _pre_storage_gpio() {}
void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}
void _late_setup_gpio() {}

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    hal_buttons_poll_2();
}
