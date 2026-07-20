#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX(void) {
    { auto c = _bus.config();
      c.spi_host    = SPI3_HOST;        // display has its own SPI pins (35/36), keep it off the SD/ETH bus
      c.spi_mode    = 0;
      c.freq_write  = 40000000;
      c.freq_read   = 16000000;
      c.spi_3wire   = false;
      c.use_lock    = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk    = 36;
      c.pin_mosi    = 35;
      c.pin_miso    = -1;
      c.pin_dc      = 46;
      _bus.config(c);
      _panel.setBus(&_bus);
    }
    { auto c = _panel.config();
      c.pin_cs   = 45;
      c.pin_rst  = 47;      // ⚠ see note below - this clashes with your touch RST
      c.pin_busy = -1;
      c.panel_width  = 240;
      c.panel_height = 320; // set to 240 if your panel is 240x240
      c.offset_x = 0;
      c.offset_y = 0;
      c.readable  = false;
      c.invert    = false;  // flip to true if the image looks photo-negative
      c.rgb_order = false;  // flip to true if red/blue are swapped (you were using BGR)
      c.bus_shared = false;
      _panel.config(c);
    }
    setPanel(&_panel);
  }
};
LGFX tft;