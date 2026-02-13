#include "gui.h"
#include <stdio.h>


static void nav_btn_event_handler(lv_event_t * e) {

    if(tv == NULL) {
        printf("Error: TileView 'tv' is NULL!\n");
        return;
    }

    intptr_t dir = (intptr_t)lv_event_get_user_data(e); 

    lv_obj_t * act_tile = lv_tileview_get_tile_act(tv);
    if(act_tile == NULL) return;

    int current_col = lv_obj_get_x(act_tile) / 800;
    int next_col = current_col + (int)dir;

    if(next_col < 0) next_col = 0;
    if(next_col > 2) next_col = 2; 

    lv_obj_set_tile_id(tv, next_col, 0, LV_ANIM_ON);
}

void create_navigation_bar(lv_obj_t * parent) {
    // 1. Create a container at the bottom
    lv_obj_t * nav_cont = lv_obj_create(parent);
    lv_obj_set_size(nav_cont, 800, 60);
    lv_obj_align(nav_cont, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_opa(nav_cont, LV_OPA_TRANSP, 0); 
    lv_obj_set_style_border_width(nav_cont, 0, 0);

    // 2. PREVIOUS Button
    lv_obj_t * btn_prev = lv_btn_create(nav_cont);
    lv_obj_set_size(btn_prev, 100, 40);
    lv_obj_align(btn_prev, LV_ALIGN_LEFT_MID, 10, 0);
    lv_obj_add_event_cb(btn_prev, nav_btn_event_handler, LV_EVENT_CLICKED, (void*)-1);
    
    lv_obj_t * label_prev = lv_label_create(btn_prev);
    lv_label_set_text(label_prev, LV_SYMBOL_LEFT " PREV");
    lv_obj_center(label_prev);

    // 3. NEXT Button
    lv_obj_t * btn_next = lv_btn_create(nav_cont);
    lv_obj_set_size(btn_next, 100, 40);
    lv_obj_align(btn_next, LV_ALIGN_RIGHT_MID, -10, 0);
    lv_obj_add_event_cb(btn_next, nav_btn_event_handler, LV_EVENT_CLICKED, (void*)1);

    lv_obj_t * label_next = lv_label_create(btn_next);
    lv_label_set_text(label_next, "NEXT " LV_SYMBOL_RIGHT);
    lv_obj_center(label_next);
}