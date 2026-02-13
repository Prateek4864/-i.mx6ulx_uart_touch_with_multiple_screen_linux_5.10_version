#include "gui.h"

LV_IMG_DECLARE(screen_operatorview_Base); 

static lv_obj_t * selection_symbol = NULL;
static lv_obj_t * boxes[5]; // Array to keep track of right-side boxes

static void row_click_event_handler(lv_event_t * e) {
    lv_obj_t * target_box = lv_event_get_user_data(e); // Get the associated right box

    // 1. Reset all boxes to transparent first
    for(int i = 0; i < 5; i++) {
        lv_obj_set_style_bg_opa(boxes[i], LV_OPA_TRANSP, 0);
    }

    // 2. Highlight the clicked box teal/blue
    lv_obj_set_style_bg_color(target_box, lv_color_make(0, 150, 150), 0);
    lv_obj_set_style_bg_opa(target_box, LV_OPA_COVER, 0);

    // 3. Move the selection symbol instantly
    if(selection_symbol != NULL) {
        lv_obj_set_parent(selection_symbol, target_box);
        lv_obj_center(selection_symbol);
    }
}

void create_operator_view(lv_obj_t * parent) {
    /* 1. Background Image */
    lv_obj_t * bg = lv_img_create(parent);
    lv_img_set_src(bg, &screen_operatorview_Base);
    lv_obj_center(bg);

    /* 2. Header Style (Lime-Yellow as per photo) */
    lv_obj_t * header = lv_label_create(bg);
    lv_label_set_text(header, "SET CODE - OPERATOR VIEW");
    lv_obj_set_style_text_font(header, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(header, lv_color_black(), 0);
    lv_obj_set_style_text_align(header, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_all(header, 10, 0);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 48); 

    /* 3. Global Style for White Labels */
    static lv_style_t style_text;
    lv_style_init(&style_text);
    lv_style_set_text_font(&style_text, &lv_font_montserrat_28);
    lv_style_set_text_color(&style_text, lv_color_white());

    /* 4. MANUAL COORDINATE ARRAYS */
    const char * manual_ids[] = {"001", "002", "003", "004", "005"};
    const char * manual_names[] = {"VIEW ADC COUNTS", "VIEW OFFSETS", "VIEW SET POINTS", "VIEW MAIN FALLS", "VIEW CRANE DETAILS"};

    int id_x[] = {80, 76, 76, 75, 75}; 
    int id_y[] = {150, 207, 262, 319, 373};
    int name_x[] = {215, 215, 215, 215, 215}; 
    int name_y[] = {150, 207, 264, 322, 375};

    for(int i = 0; i < 5; i++) {
        /* RIGHT SIDE SELECTION BOX */
        boxes[i] = lv_obj_create(bg);
        lv_obj_set_size(boxes[i], 58, 34);
        lv_obj_set_pos(boxes[i], 642, id_y[i] - 5); //set the < box with blue
        lv_obj_set_style_border_width(boxes[i], 2, 0);
        lv_obj_set_style_border_color(boxes[i], lv_color_make(0, 255, 255), 0);
        lv_obj_set_style_radius(boxes[i], 4, 0);

        /* CLICK AREA (Invisible button across the row) */
        lv_obj_t * row_btn = lv_btn_create(bg);
        lv_obj_set_size(row_btn, 720, 55);
        lv_obj_set_pos(row_btn, 40, id_y[i] - 10); 
        lv_obj_set_style_bg_opa(row_btn, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(row_btn, 0, 0);
        lv_obj_set_style_shadow_width(row_btn, 0, 0);
        /* Pass the specific box as user data to the handler */
        lv_obj_add_event_cb(row_btn, row_click_event_handler, LV_EVENT_CLICKED, (void*)boxes[i]);

        /* ID Labels */
        lv_obj_t * id_lbl = lv_label_create(bg); 
        lv_label_set_text(id_lbl, manual_ids[i]);
        lv_obj_add_style(id_lbl, &style_text, 0);
        lv_obj_set_pos(id_lbl, id_x[i], id_y[i]);

        /* Name Labels */
        lv_obj_t * name_lbl = lv_label_create(bg);
        lv_label_set_text(name_lbl, manual_names[i]);
        lv_obj_add_style(name_lbl, &style_text, 0);
        lv_obj_set_pos(name_lbl, name_x[i], name_y[i]);

        /* INITIAL STATE FOR FIRST ITEM */
        if(i == 0) {
            selection_symbol = lv_label_create(boxes[i]);
            lv_label_set_text(selection_symbol, "<");
            lv_obj_set_style_text_color(selection_symbol, lv_color_white(), 0);
            lv_obj_set_style_text_font(selection_symbol, &lv_font_montserrat_28, 0);
            lv_obj_center(selection_symbol);
            
            // Set initial highlight for box 0
            lv_obj_set_style_bg_color(boxes[i], lv_color_make(0, 150, 150), 0);
            lv_obj_set_style_bg_opa(boxes[i], LV_OPA_COVER, 0);
        } else {
            lv_obj_set_style_bg_opa(boxes[i], LV_OPA_TRANSP, 0);
        }
    }
}