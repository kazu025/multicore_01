#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

//--------------------------------------------
// Core1の処理
//--------------------------------------------
void core1_entry() {
    bool flag = true;
    while (true) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, flag);
        flag = !flag;
        sleep_ms(200);
    }
}

//--------------------------------------------
// メイン関数（Core0）
//--------------------------------------------
int main() {
    stdio_init_all();

    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed!\n");
        return -1;
    }

    // Core1を起動
    multicore_launch_core1(core1_entry);
    
    const uint LED0_PIN = 15; // Picoでは別LEDピンを使う
    bool flag = true;
    gpio_init(LED0_PIN);
    gpio_set_dir(LED0_PIN, GPIO_OUT);

    // Core0側処理
    while (true) {

        gpio_put(LED0_PIN, flag);
        flag = !flag;
        sleep_ms(500);
    }

    cyw43_arch_deinit();
    return 0;
}

