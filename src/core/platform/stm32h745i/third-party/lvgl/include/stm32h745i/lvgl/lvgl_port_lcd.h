/*
 * lvgl_port_lcd.h
 *
 *  Updated for LVGL v9.x
 *  Original: Ahmet Alperen Bulut / github.com/ahmetalperenbulut
 */

#ifndef INC_LVGL_PORT_LCD_H_
#define INC_LVGL_PORT_LCD_H_

#ifdef __cplusplus
 extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/

#define LCD_INSTANCE    (0)

/* SDRAM not used by the port, free for the application (e.g. a waterfall
 * buffer, kept out of the LVGL heap). The port uses 0xD0000000-0xD017E820
 * for the layer-0 framebuffer and the two LVGL draw buffers (480 x 272 x
 * ARGB8888 each); LCD_LAYER_1_ADDRESS (0xD0200000) is left alone. */
#define LVGL_PORT_SDRAM_FREE_ADDR   (0xD0180000U)
#define LVGL_PORT_SDRAM_FREE_SIZE   (0xD0200000U - LVGL_PORT_SDRAM_FREE_ADDR)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * @brief Initialize LCD display for LVGL v9
 */
void LCD_init(void);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
 }
#endif


#endif /* INC_LVGL_PORT_LCD_H_ */
