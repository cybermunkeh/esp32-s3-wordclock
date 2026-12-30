#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "esp_log.h"

#ifndef WC_RATE
#define WC_RATE 48000
#endif
#ifndef WC_GPIO
#define WC_GPIO 4
#endif

_Static_assert(WC_RATE == 44100 || WC_RATE == 48000 || WC_RATE == 88200 ||
               WC_RATE == 96000 || WC_RATE == 176400 || WC_RATE == 192000,
               "Unsupported word clock rate");
_Static_assert(WC_GPIO >= 0 && WC_GPIO < GPIO_NUM_MAX &&
               GPIO_IS_VALID_OUTPUT_GPIO(WC_GPIO), "Invalid WS pin");

void app_main(void)
{
    i2s_chan_handle_t tx;
    i2s_chan_config_t channel = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    ESP_ERROR_CHECK(i2s_new_channel(&channel, &tx, NULL));
    const i2s_std_config_t config = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(WC_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(
            I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .ws = WC_GPIO, .bclk = I2S_GPIO_UNUSED, .mclk = I2S_GPIO_UNUSED,
            .dout = I2S_GPIO_UNUSED, .din = I2S_GPIO_UNUSED,
        },
    };
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx, &config));
    ESP_ERROR_CHECK(i2s_channel_enable(tx));
    ESP_LOGI("wordclock", "WS GPIO%d, nominal %d Hz", WC_GPIO, WC_RATE);

    // Keep DMA fed with complete stereo frames. Hardware generates both WS edges.
    static const uint32_t silence[256][2] = {0};
    for (;;) {
        size_t written = 0;
        ESP_ERROR_CHECK(i2s_channel_write(tx, silence, sizeof silence, &written, 1000));
        ESP_ERROR_CHECK(written == sizeof silence ? ESP_OK : ESP_FAIL);
    }
}
