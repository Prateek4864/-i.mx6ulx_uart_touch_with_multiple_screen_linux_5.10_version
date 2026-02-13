#include "lvgl/lvgl.h"
#include "gui.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

/* --- Global Variable Definitions --- */
lv_obj_t * tv = NULL;
lv_obj_t * bg_img = NULL;
lv_obj_t * data_labels[9] = {NULL}; 
lv_obj_t * status_box = NULL;  
lv_obj_t * status_label = NULL; 

static int ui_ready = 0;

/* Driver prototypes */
void fbdev_init(void);
void fbdev_flush(struct _lv_disp_drv_t * drv, const lv_area_t * area, lv_color_t * color_p);
void evdev_init(void);
void evdev_read(struct _lv_indev_drv_t * drv, lv_indev_data_t * data);


void handle_binary_packet(unsigned char * buf) {
    if (!ui_ready) return; 

    int raw_vals[9];
    /* 1. Extract raw integers */
    raw_vals[0] = (buf[3] << 8) | buf[4];   /* DUTY */
    raw_vals[1] = (buf[5] << 8) | buf[6];   /* BOOM HT (Raw) */
    raw_vals[2] = (buf[9] << 8) | buf[10];  /* MB LEN (Divide by 10) */
    raw_vals[3] = (buf[15] << 8) | buf[16]; /* WIND SPD (Raw) */
    raw_vals[4] = (buf[13] << 8) | buf[14]; /* SWL (Divide by 10) */
    raw_vals[5] = (buf[11] << 8) | buf[12]; /* LOAD (Divide by 10) */
    raw_vals[6] = (buf[7] << 8) | buf[8];   /* RADIUS (Divide by 10) */
    
    /* FIX FOR NEGATIVE ANGLE: Cast to 'short' to allow negative values */
    raw_vals[7] = (short)((buf[5] << 8) | buf[6]); /* ANGLE (Signed Raw) */
    
    /* Calculate SWL% */
    raw_vals[8] = (raw_vals[4] > 0) ? (raw_vals[5] * 100) / raw_vals[4] : 0;

    /* 2. Status Code Logic (Byte 16) */
    int status_code = buf[16]; 
    if(status_label && status_box) {
        lv_obj_set_style_bg_opa(status_box, LV_OPA_COVER, 0);
        
        switch(status_code) {
            case 0: lv_label_set_text(status_label, "SAFE");
                    lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_GREEN), 0); break;

            case 1: lv_label_set_text(status_label, "CUT OFF");
                    lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_RED), 0); break;

            case 3: lv_label_set_text(status_label, "NLZ CUT OFF");
                    lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_RED), 0); break;

            case 4: lv_label_set_text(status_label, "A2B");
                    lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_RED), 0); break;

            default: lv_label_set_text(status_label, "SAFE");
                     lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_GREEN), 0); break;
        }
    }

/* 3. Update Labels with Units */
    for(int i = 0; i < 9; i++) {
        if(data_labels[i] != NULL) {
            
            /* Logic for Labels without Division (Whole Numbers) */
            if(i == 0)      lv_label_set_text_fmt(data_labels[i], "%d", raw_vals[i]);      // DUTY
            else if(i == 1) lv_label_set_text_fmt(data_labels[i], "%dM", raw_vals[i]);    // BOOM HT
            else if(i == 3) lv_label_set_text_fmt(data_labels[i], "%d", raw_vals[i]); // WIND
            else if(i == 7) lv_label_set_text_fmt(data_labels[i], "%d°", raw_vals[i]);     // ANGLE

            /* Logic for Labels with /10 Division (Decimals) */
            else {
                int whole = raw_vals[i] / 10;
                int decimal = abs(raw_vals[i] % 10);
                
                if(i == 2 || i == 6)      // MB LEN and RADIUS type 
                    lv_label_set_text_fmt(data_labels[i], "%d.%dM", whole, decimal);
                else if(i == 4 || i == 5) // SWL and LOAD
                    lv_label_set_text_fmt(data_labels[i], "%d.%dT", whole, decimal);
            }

            /* Apply colors based on thresholds */
            if (raw_vals[i] < 600) lv_obj_set_style_text_color(data_labels[i], lv_palette_main(LV_PALETTE_GREEN), 0);
            else if (raw_vals[i] < 900) lv_obj_set_style_text_color(data_labels[i], lv_palette_main(LV_PALETTE_YELLOW), 0);
            else lv_obj_set_style_text_color(data_labels[i], lv_palette_main(LV_PALETTE_RED), 0);
        }
    }
}

int main(void) {
    lv_init();
    fbdev_init();
    evdev_init();

    static lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf1[800 * 100]; 
    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, 800 * 100);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &draw_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res = 800;
    disp_drv.ver_res = 480;
    lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv);

    tv = lv_tileview_create(lv_scr_act());
    lv_obj_t * t1 = lv_tileview_add_tile(tv, 0, 0, LV_DIR_HOR);
    lv_obj_t * t2 = lv_tileview_add_tile(tv, 1, 0, LV_DIR_HOR);

    lv_obj_t * t_op_view = lv_tileview_add_tile(tv, 2, 0, LV_DIR_HOR); // Tile for Operator View
    create_operator_view(t_op_view);

    create_image_dashboard(t1);
    // create_navigation_bar(t1);
    create_screen_settings(t2);
    //create_navigation_bar(t2);
    //create_new_screen(t3);
    //create_navigation_bar(t3);

    ui_ready = 1; 
    uart_init("/dev/ttymxc2");

    unsigned char rx_buf[19];
    int p = 0;
    while(1) {
        lv_timer_handler();
        unsigned char b;
        while (uart_read_data((char*)&b, 1) > 0) {
            if (p == 0 && b != 0x24) continue; 
            rx_buf[p++] = b;
            if (p >= 19) {
                if (rx_buf[18] == 0x23) handle_binary_packet(rx_buf);
                p = 0;
                break; 
            }
        }
        usleep(5000); 
    }
    return 0;
} 