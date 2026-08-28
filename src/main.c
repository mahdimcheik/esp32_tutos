#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BLINK_GPIO GPIO_NUM_2
#define BUTTON_GPIO GPIO_NUM_0  // BOOT button, active low

void app_main() {
    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_pullup_en(BUTTON_GPIO);

    bool blink_enabled = false;   // whether the LED is currently allowed to blink
    bool led_state = false;       // current on/off state of the LED
    int last_button_level = 1;    // previous button reading, used to detect a new press
    TickType_t last_toggle_time = 0; // when blink mode was last toggled (for debounce)
    TickType_t last_blink_time = 0;  // when the LED last changed state (for blink timing)

    while (1) {
        TickType_t now = xTaskGetTickCount();

        // Detect a button press: level just went from released (1) to pressed (0).
        // The debounce check ignores presses that happen too soon after the last toggle.
        int button_level = gpio_get_level(BUTTON_GPIO);
        if (button_level == 0 && last_button_level == 1 &&
            (now - last_toggle_time) > pdMS_TO_TICKS(200)) {
            blink_enabled = !blink_enabled;
            last_toggle_time = now;
            if (!blink_enabled) {
                // Make sure the LED ends up off when blink mode is turned off,
                // instead of possibly freezing in the "on" state.
                gpio_set_level(BLINK_GPIO, 0);
                led_state = false;
            }
        }
        last_button_level = button_level;

        // Flip the LED every 500ms, but only while blink mode is enabled.
        if (blink_enabled && (now - last_blink_time) > pdMS_TO_TICKS(500)) {
            led_state = !led_state;
            gpio_set_level(BLINK_GPIO, led_state);
            last_blink_time = now;
        }

        // Short delay keeps button response snappy without busy-waiting the CPU.
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}