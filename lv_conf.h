#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

#if 1 /* Enable content */

/*====================
   COLOR SETTINGS
 *====================*/
#define LV_COLOR_DEPTH     32        /* Matches your fbset output */
#define LV_COLOR_16_SWAP   0
#define LV_COLOR_SCREEN_TRANSP 0

/*=========================
   MEMORY SETTINGS
 *=========================*/
#define LV_MEM_CUSTOM      0
#define LV_MEM_SIZE        (512U * 1024U) /* Increased to 512KB for images and 8 gauges */
#define LV_MEM_ADR         0
#define LV_MEM_UNIT_SIZE   4

/*====================
   HAL SETTINGS
 *====================*/
#ifndef CUSTOM_TICK_DEFINED
#define CUSTOM_TICK_DEFINED
#include <sys/time.h>
#include <stddef.h>
static inline uint32_t custom_tick_get(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000U) + (tv.tv_usec / 1000U);
}
#endif

#define LV_TICK_CUSTOM     1
#if LV_TICK_CUSTOM
    #define LV_TICK_CUSTOM_INCLUDE <stdint.h>
    #define LV_TICK_CUSTOM_SYS_TIME_EXPR custom_tick_get()
#endif

/*=====================
   WIDGETS USAGE
 *=====================*/
#define LV_USE_ARC          1
#define LV_USE_BAR          1
#define LV_USE_BTN          1
#define LV_USE_CHART        1
#define LV_USE_LABEL        1
#define LV_USE_LINE         1
#define LV_USE_IMG          1  /* MUST be 1 for your background image */

/*====================
   FONT USAGE
 *====================*/
#define LV_FONT_MONTSERRAT_14    1
#define LV_FONT_MONTSERRAT_28    1  /* For "Klug Avalon" Title */
#define LV_FONT_DEFAULT          &lv_font_montserrat_14

/*===================
   WIDGET FEATURES
 *===================*/
#define LV_USE_ANIMATION     1
#define LV_USE_SHADOW        1
#define LV_USE_BLEND_MODES   1
#define LV_USE_OPA_SCALE     1

#endif /* End of 1 */
#endif /* End of file guard */