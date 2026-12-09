#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: Container 1 Card
//

void init_style_container_1_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xb9f6ca));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_bg_grad_color(style, lv_color_hex(0x00cfff));
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 3);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_radius(style, 15);
    lv_style_set_shadow_width(style, 50);
    lv_style_set_shadow_ofs_x(style, 5);
    lv_style_set_shadow_ofs_y(style, 5);
    lv_style_set_shadow_color(style, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(style, 150);
};

lv_style_t *get_style_container_1_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container_1_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Container 4 card
//

void init_style_container_4_card_MAIN_DEFAULT(lv_style_t *style) {
    init_style_container_1_card_MAIN_DEFAULT(style);
    
    lv_style_set_bg_color(style, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_color(style, lv_color_hex(0xb9f6ca));
    lv_style_set_border_width(style, 5);
};

lv_style_t *get_style_container_4_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container_4_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container_4_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container_4_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container_4_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container_4_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Container 2 Card
//

void init_style_container_2_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x00cfff));
    lv_style_set_radius(style, 15);
    lv_style_set_shadow_width(style, 50);
    lv_style_set_shadow_ofs_x(style, 5);
    lv_style_set_shadow_ofs_y(style, 5);
    lv_style_set_shadow_opa(style, 150);
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_bg_grad_color(style, lv_color_hex(0xb9f6ca));
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 3);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_shadow_color(style, lv_color_hex(0x000000));
};

lv_style_t *get_style_container_2_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container_2_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container_2_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container_2_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container_2_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container_2_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Tab Card
//

void init_style_tab_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xffffff));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_bg_grad_color(style, lv_color_hex(0xb9f6ca));
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 5);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_radius(style, 25);
};

lv_style_t *get_style_tab_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_tab_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_tab_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_tab_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_tab_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_tab_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Container 3 Card
//

void init_style_container_3_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_grad_color(style, lv_color_hex(0xff6d00));
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_color(style, lv_color_hex(0xffe0b2));
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 3);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_shadow_width(style, 50);
    lv_style_set_shadow_ofs_x(style, 5);
    lv_style_set_shadow_ofs_y(style, 5);
    lv_style_set_shadow_color(style, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(style, 150);
    lv_style_set_radius(style, 10);
};

lv_style_t *get_style_container_3_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_container_3_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_container_3_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_container_3_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_container_3_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_container_3_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Button 1 Card
//

void init_style_button_1_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xffe0b2));
    lv_style_set_bg_grad_color(style, lv_color_hex(0xff6d00));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 3);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_shadow_width(style, 50);
    lv_style_set_shadow_ofs_x(style, 5);
    lv_style_set_shadow_ofs_y(style, 5);
    lv_style_set_shadow_color(style, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(style, 150);
    lv_style_set_radius(style, 10);
};

lv_style_t *get_style_button_1_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_button_1_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_button_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_button_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_button_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_button_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: Label 1 Card
//

void init_style_label_1_card_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xffe0b2));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_bg_grad_dir(style, LV_GRAD_DIR_VER);
    lv_style_set_bg_grad_color(style, lv_color_hex(0xff6d00));
    lv_style_set_border_color(style, lv_color_hex(0x000000));
    lv_style_set_border_opa(style, 255);
    lv_style_set_border_width(style, 3);
    lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT);
    lv_style_set_shadow_width(style, 50);
    lv_style_set_shadow_ofs_x(style, 5);
    lv_style_set_shadow_ofs_y(style, 5);
    lv_style_set_shadow_color(style, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(style, 150);
    lv_style_set_radius(style, 10);
    lv_style_set_text_color(style, lv_color_hex(0x000000));
    lv_style_set_text_opa(style, 255);
    lv_style_set_text_font(style, &lv_font_montserrat_20);
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
    lv_style_set_text_letter_space(style, 1);
};

lv_style_t *get_style_label_1_card_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_label_1_card_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_label_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_label_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_label_1_card(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_label_1_card_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_container_1_card,
        add_style_container_4_card,
        add_style_container_2_card,
        add_style_tab_card,
        add_style_container_3_card,
        add_style_button_1_card,
        add_style_label_1_card,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_container_1_card,
        remove_style_container_4_card,
        remove_style_container_2_card,
        remove_style_tab_card,
        remove_style_container_3_card,
        remove_style_button_1_card,
        remove_style_label_1_card,
    };
    remove_style_funcs[styleIndex](obj);
}