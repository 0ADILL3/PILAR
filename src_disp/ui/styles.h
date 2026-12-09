#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: Container 1 Card
lv_style_t *get_style_container_1_card_MAIN_DEFAULT();
void add_style_container_1_card(lv_obj_t *obj);
void remove_style_container_1_card(lv_obj_t *obj);

// Style: Container 4 card
lv_style_t *get_style_container_4_card_MAIN_DEFAULT();
void add_style_container_4_card(lv_obj_t *obj);
void remove_style_container_4_card(lv_obj_t *obj);

// Style: Container 2 Card
lv_style_t *get_style_container_2_card_MAIN_DEFAULT();
void add_style_container_2_card(lv_obj_t *obj);
void remove_style_container_2_card(lv_obj_t *obj);

// Style: Tab Card
lv_style_t *get_style_tab_card_MAIN_DEFAULT();
void add_style_tab_card(lv_obj_t *obj);
void remove_style_tab_card(lv_obj_t *obj);

// Style: Container 3 Card
lv_style_t *get_style_container_3_card_MAIN_DEFAULT();
void add_style_container_3_card(lv_obj_t *obj);
void remove_style_container_3_card(lv_obj_t *obj);

// Style: Button 1 Card
lv_style_t *get_style_button_1_card_MAIN_DEFAULT();
void add_style_button_1_card(lv_obj_t *obj);
void remove_style_button_1_card(lv_obj_t *obj);

// Style: Label 1 Card
lv_style_t *get_style_label_1_card_MAIN_DEFAULT();
void add_style_label_1_card(lv_obj_t *obj);
void remove_style_label_1_card(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/