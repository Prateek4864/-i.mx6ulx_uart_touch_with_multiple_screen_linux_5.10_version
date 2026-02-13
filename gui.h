#ifndef GUI_H
#define GUI_H

#include "lvgl/lvgl.h"

/* Global Shared Pointers */
extern lv_obj_t * tv;
extern lv_obj_t * bg_img;
extern lv_obj_t * data_labels[9];
extern lv_obj_t * status_box;   
extern lv_obj_t * status_label; 

/* Prototypes */
void create_image_dashboard(lv_obj_t * parent);
void create_screen_settings(lv_obj_t * parent);
void create_navigation_bar(lv_obj_t * parent);
//void create_new_screen(lv_obj_t * parent);


int uart_init(const char * device);
int uart_read_data(char * buffer, int len);

#endif