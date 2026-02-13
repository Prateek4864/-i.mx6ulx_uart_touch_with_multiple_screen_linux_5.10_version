#include "gui.h"
#include <stdio.h>


LV_IMG_DECLARE(background); 

void create_image_dashboard(lv_obj_t * parent) {
    /* 1. Create the Background */
    bg_img = lv_img_create(parent);
    lv_img_set_src(bg_img, &background);
    lv_obj_center(bg_img);

    /* 2. Setup Label Style */
    static lv_style_t style_data;
    lv_style_init(&style_data);
    lv_style_set_text_font(&style_data, &lv_font_montserrat_28);
    lv_style_set_text_color(&style_data, lv_color_white());

    /* 3. Manually position each reading in its box */
    
    // DUTY (Top Left)
    data_labels[0] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[0], &style_data, 0);
    lv_obj_set_pos(data_labels[0], 75, 40); 


    // 70 is right And left 
    // 42 is up down if i incrase the text shit down side 

    // BOOM HT (2nd Left)
    data_labels[1] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[1], &style_data, 0);
    lv_obj_set_pos(data_labels[1], 65, 150);

    // BOOM LEN (3rd Left)
    data_labels[2] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[2], &style_data, 0);
    lv_obj_set_pos(data_labels[2], 55, 256);

    // WIND SPD (Bottom Left)
    data_labels[3] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[3], &style_data, 0);
    lv_obj_set_pos(data_labels[3], 75, 368);

    // SWL (Top Right)
    data_labels[4] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[4], &style_data, 0);
    lv_obj_set_pos(data_labels[4], 690, 42);

    // LOAD (2nd Right)
    data_labels[5] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[5], &style_data, 0);
    lv_obj_set_pos(data_labels[5], 690, 150);

    // RADIUS (3rd Right)
    data_labels[6] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[6], &style_data, 0);
    lv_obj_set_pos(data_labels[6], 680, 256);

    // ANGLE (Bottom Right)
    data_labels[7] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[7], &style_data, 0);
    lv_obj_set_pos(data_labels[7], 702, 370);

    // SWL % (Bottom Center)
    data_labels[8] = lv_label_create(bg_img);
    lv_obj_add_style(data_labels[8], &style_data, 0);
    lv_obj_set_pos(data_labels[8], 368, 370); 
    
    /* Initialize all with placeholder text */
    for(int i = 0; i < 9; i++) {
        lv_label_set_text(data_labels[i], "0.0");
    }


status_box = lv_obj_create(bg_img); 
    lv_obj_set_size(status_box, 210, 40);
    lv_obj_set_pos(status_box, 320, 20); 
    
    lv_obj_set_style_bg_opa(status_box, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(status_box, lv_palette_main(LV_PALETTE_GREEN), 0);
    lv_obj_set_style_radius(status_box, 8, 0);
    lv_obj_set_style_border_width(status_box, 2, 0);
    lv_obj_set_style_border_color(status_box, lv_color_white(), 0);

    /* Status Label */
    status_label = lv_label_create(status_box);
    lv_label_set_text(status_label, "SAFE");
    
    /* Use font 28 as it's already verified in your build */
    lv_obj_set_style_text_font(status_label, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(status_label, lv_color_white(), 0);
    lv_obj_center(status_label);


}