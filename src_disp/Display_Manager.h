#pragma once

#include <Arduino.h>
#include <lvgl.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <TAMC_GT911.h>

#define TFT_BL    2
#define TOUCH_SDA 19
#define TOUCH_SCL 20
#define TOUCH_INT 13
#define TOUCH_RST 38

class LGFX : public lgfx::LGFX_Device
{
    lgfx::Bus_RGB _bus_instance;
    lgfx::Panel_RGB _panel_instance;
  public:
    LGFX(void);
};

class Display_Manager
{
  private:
    static LGFX _lcd;
    static TAMC_GT911 _ts;

    lv_disp_draw_buf_t _draw_buf;
    lv_color_t* _buf1;
    lv_disp_drv_t _disp_drv;
    lv_indev_drv_t _indev_drv;

    static void dispFlushCb(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p);
    static void touchpadReadCb(lv_indev_drv_t* indev_driver, lv_indev_data_t* data);

  public:
    Display_Manager();
    bool begin();
    void update();
    void setBrightness(uint8_t duty);
};