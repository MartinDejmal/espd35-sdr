#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "espd_lcd.h"
#include "driver/gpio.h"

class ESPDPanel : public lgfx::Panel_ILI9488IPS {
protected:
    const uint8_t *getInitCommands(uint8_t index) const override {
        /* MCU software restarts leave the LCD powered. Always reset its
         * command state before the IPS initialization sequence. */
        static constexpr uint8_t reset[]={0x01,CMD_INIT_DELAY,150,0xff,0xff};
        return index==0?reset:lgfx::Panel_ILI9488IPS::getInitCommands(index-1);
    }
};
class ESPDLcd : public lgfx::LGFX_Device {
    lgfx::Bus_SPI bus;
    ESPDPanel panel;
public:
    ESPDLcd() {
        auto b=bus.config();
        b.spi_host=SPI2_HOST;b.spi_mode=0;b.freq_write=20000000;b.freq_read=1000000;
        b.spi_3wire=false;b.use_lock=true;b.dma_channel=0;
        b.pin_sclk=14;b.pin_mosi=13;b.pin_miso=12;b.pin_dc=32;
        bus.config(b);panel.setBus(&bus);
        auto p=panel.config();
        p.pin_cs=15;p.pin_rst=-1;p.pin_busy=-1;
        p.memory_width=p.panel_width=320;p.memory_height=p.panel_height=480;
        p.offset_x=p.offset_y=0;p.offset_rotation=0;
        p.readable=false;p.rgb_order=false;p.invert=false;
        panel.config(p);setPanel(&panel);
    }
};
static ESPDLcd screen;
static lgfx::rgb888_t scanline[480];
extern "C" void espd_lcd_init(void) {
    gpio_reset_pin(GPIO_NUM_33);gpio_set_direction(GPIO_NUM_33,GPIO_MODE_OUTPUT);gpio_set_level(GPIO_NUM_33,0);
    screen.init();screen.setRotation(1);screen.setColorDepth(24);
    screen.fillScreen(0);gpio_set_level(GPIO_NUM_33,1);
}
extern "C" void espd_lcd_row(int y,const uint32_t *rgb) {
    for(int x=0;x<480;x++) {
        scanline[x].r=rgb[x]>>16;scanline[x].g=rgb[x]>>8;scanline[x].b=rgb[x];
    }
    screen.pushImage(0,y,480,1,scanline);
}
extern "C" void espd_lcd_cmd(uint8_t c,const uint8_t *params,int n) {
    screen.startWrite();screen.writeCommand(c);
    for(int j=0;j<n;j++)screen.writeData(params[j]);
    screen.endWrite();
}
extern "C" uint32_t espd_lcd_id(void) {return screen.getPanel()->readCommand(0xd3,0,4);}
