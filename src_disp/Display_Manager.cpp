#include "Display_Manager.h"

LGFX Display_Manager::_lcd;
TAMC_GT911 Display_Manager::_ts(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, 800, 480);

LGFX::LGFX(void)
{
  {
    auto cfg = _panel_instance.config();
    cfg.memory_width  = 800;
    cfg.memory_height = 480;
    cfg.panel_width   = 800;
    cfg.panel_height  = 480;
    cfg.offset_x      = 0;
    cfg.offset_y      = 0;
    _panel_instance.config(cfg);
  }
  {
    auto cfg = _bus_instance.config();
    cfg.panel = &_panel_instance;
    cfg.pin_d0  = GPIO_NUM_8;  // B0
    cfg.pin_d1  = GPIO_NUM_3;  // B1
    cfg.pin_d2  = GPIO_NUM_46; // B2
    cfg.pin_d3  = GPIO_NUM_9;  // B3
    cfg.pin_d4  = GPIO_NUM_1;  // B4
    cfg.pin_d5  = GPIO_NUM_5;  // G0
    cfg.pin_d6  = GPIO_NUM_6;  // G1
    cfg.pin_d7  = GPIO_NUM_7;  // G2
    cfg.pin_d8  = GPIO_NUM_15; // G3
    cfg.pin_d9  = GPIO_NUM_16; // G4
    cfg.pin_d10 = GPIO_NUM_4;  // G5
    cfg.pin_d11 = GPIO_NUM_45; // R0
    cfg.pin_d12 = GPIO_NUM_48; // R1
    cfg.pin_d13 = GPIO_NUM_47; // R2
    cfg.pin_d14 = GPIO_NUM_21; // R3
    cfg.pin_d15 = GPIO_NUM_14; // R4

    cfg.pin_henable = GPIO_NUM_40;
    cfg.pin_vsync   = GPIO_NUM_41;
    cfg.pin_hsync   = GPIO_NUM_39;
    cfg.pin_pclk    = GPIO_NUM_42;
    cfg.freq_write  = 14000000;

    cfg.hsync_polarity    = 0;
    cfg.hsync_front_porch = 8;
    cfg.hsync_pulse_width = 4;
    cfg.hsync_back_porch  = 8;
    cfg.vsync_polarity    = 0;
    cfg.vsync_front_porch = 8;
    cfg.vsync_pulse_width = 4;
    cfg.vsync_back_porch  = 8;
    cfg.pclk_idle_high    = 1;
    _bus_instance.config(cfg);
  }
  _panel_instance.setBus(&_bus_instance);
  setPanel(&_panel_instance);
}

Display_Manager::Display_Manager() : _buf1(nullptr) {}

bool Display_Manager::begin()
{
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  _lcd.init();
  _ts.begin();
  _ts.setRotation(ROTATION_INVERTED);

  lv_init();

  size_t buf_size = 800 * 48;
  _buf1 = (lv_color_t*)heap_caps_malloc(buf_size * sizeof(lv_color_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (_buf1 == nullptr) {return false;}

  lv_disp_draw_buf_init(&_draw_buf, _buf1, nullptr, buf_size);

  lv_disp_drv_init(&_disp_drv);
  _disp_drv.hor_res = 800;
  _disp_drv.ver_res = 480;
  _disp_drv.flush_cb = Display_Manager::dispFlushCb;
  _disp_drv.draw_buf = &_draw_buf;
  lv_disp_drv_register(&_disp_drv);

  lv_indev_drv_init(&_indev_drv);
  _indev_drv.type = LV_INDEV_TYPE_POINTER;
  _indev_drv.read_cb = Display_Manager::touchpadReadCb;
  lv_indev_drv_register(&_indev_drv);

  return true;
}

void Display_Manager::update() {lv_timer_handler();}

void Display_Manager::setBrightness(uint8_t duty) {analogWrite(TFT_BL, duty);}

void Display_Manager::dispFlushCb(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p)
{
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  _lcd.startWrite();
  _lcd.setAddrWindow(area->x1, area->y1, w, h);
  _lcd.writePixels((lgfx::rgb565_t*)&color_p->full, w * h);
  _lcd.endWrite();

  lv_disp_flush_ready(disp);
}

void Display_Manager::touchpadReadCb(lv_indev_drv_t* indev_driver, lv_indev_data_t* data)
{
  _ts.read();
  if (_ts.isTouched)
  {
    data->state = LV_INDEV_STATE_PR;
    data->point.x = _ts.points[0].x;
    data->point.y = _ts.points[0].y;
  }
  else
  {
    data->state = LV_INDEV_STATE_REL;
  }
}