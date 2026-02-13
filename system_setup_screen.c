#include "gui.h"

LV_IMG_DECLARE(Screen_06_Base); 

static lv_obj_t * selection_symbol = NULL;
static lv_obj_t * boxes[5]; // Array to keep track of all boxes

static void menu_event_handler(lv_event_t * e) {
    lv_obj_t * target_box = lv_event_get_target(e);
    intptr_t index = (intptr_t)lv_event_get_user_data(e);

    // 1. Reset all boxes to transparent first
    for(int i = 0; i < 5; i++) {
        lv_obj_set_style_bg_opa(boxes[i], LV_OPA_TRANSP, 0);
    }

    // 2. Make the clicked box blue/teal
    lv_obj_set_style_bg_color(target_box, lv_color_make(0, 150, 150), 0);
    lv_obj_set_style_bg_opa(target_box, LV_OPA_COVER, 0);

    // 3. Move the selection symbol instantly
    if(selection_symbol != NULL) {
        lv_obj_set_parent(selection_symbol, target_box);
        lv_obj_center(selection_symbol);
    }

    // 4. Navigation logic
    switch(index) {
        case 0: // OPERATOR VIEW
            /* Jump directly to Tile 2 (Operator View) without sliding animations */
            lv_obj_set_tile_id(tv, 2, 0, LV_ANIM_OFF); 
            break;
        
        case 1: // OPERATOR SET
            lv_obj_set_tile_id(tv, 3, 0, LV_ANIM_OFF); 
            break;
        
        // Add additional cases for other indices as you build those screens
        default:
            break;
    }
}

void create_screen_settings(lv_obj_t * parent) {
    /* Background Image FIRST */
    lv_obj_t * bg = lv_img_create(parent);
    lv_img_set_src(bg, &Screen_06_Base); 
    lv_obj_set_size(bg, 800, 480);
    lv_obj_center(bg);

    /* Header Box */
    lv_obj_t * header_box = lv_obj_create(parent);
    lv_obj_set_size(header_box, 350, 60);
    lv_obj_align(header_box, LV_ALIGN_TOP_MID, 0, 60);
    lv_obj_set_style_bg_color(header_box, lv_color_make(0, 150, 150), 0);
    lv_obj_set_style_border_color(header_box, lv_palette_main(LV_PALETTE_CYAN), 0);
    lv_obj_set_style_border_width(header_box, 2, 0);
    lv_obj_set_style_radius(header_box, 5, 0);
    
    lv_obj_t * header_label = lv_label_create(header_box);
    lv_label_set_text(header_label, "System Setup");
    lv_obj_set_style_text_font(header_label, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(header_label, lv_color_black(), 0);
    lv_obj_center(header_label);

    /* Style for Selection Boxes */
    static lv_style_t style_box;
    lv_style_init(&style_box);
    lv_style_set_bg_opa(&style_box, LV_OPA_TRANSP);
    lv_style_set_border_color(&style_box, lv_palette_main(LV_PALETTE_CYAN));
    lv_style_set_border_width(&style_box, 2);
    lv_style_set_radius(&style_box, 4);

    const char * options[] = {"OPERATOR VIEW", "OPERATOR SET", "SUPERVISOR SET", "SITE SET", "FACTORY SET"};

    for(int i = 0; i < 5; i++) {
        /* Text Label */
        lv_obj_t * label = lv_label_create(parent);
        lv_label_set_text(label, options[i]);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_28, 0);
        lv_obj_set_style_text_color(label, lv_color_white(), 0);
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 120, 140 + (i * 60));

        /* Selection Box */
        boxes[i] = lv_btn_create(parent); 
        lv_obj_set_size(boxes[i], 65, 45);
        lv_obj_align(boxes[i], LV_ALIGN_TOP_RIGHT, -120, 130 + (i * 60));
        lv_obj_add_style(boxes[i], &style_box, 0);
        lv_obj_set_style_shadow_width(boxes[i], 0, 0);

        /* Initial Selection Symbol on first item */
        if(i == 0) {
            selection_symbol = lv_label_create(boxes[i]);
            lv_label_set_text(selection_symbol, "<");
            lv_obj_set_style_text_color(selection_symbol, lv_color_white(), 0);
            lv_obj_set_style_text_font(selection_symbol, &lv_font_montserrat_28, 0);
            lv_obj_center(selection_symbol);
            
            // Initial blue color for the first box
            lv_obj_set_style_bg_color(boxes[i], lv_color_make(0, 150, 150), 0);
            lv_obj_set_style_bg_opa(boxes[i], LV_OPA_COVER, 0);
        }

        lv_obj_add_event_cb(boxes[i], menu_event_handler, LV_EVENT_CLICKED, (void*)(intptr_t)i);
    }
}