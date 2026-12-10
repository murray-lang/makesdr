/*
 * lvgl_port_lcd.c
 *
 *  Updated for LVGL v9.x
 *  Original: Ahmet Alperen Bulut / github.com/ahmetalperenbulut
 */


/*********************
 *      INCLUDES
 *********************/
// #include <config.h>
// #include <misc_utils.h>

#include "stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h"
#include "stm32h745i/drivers/bsp/disco/stm32h745i_discovery_lcd.h"
#include "lvgl/lvgl.h"
#include <stdlib.h>
#include <stm32h745i/drivers/bsp/disco/stm32h745i_discovery_sdram.h>
#include <string.h>
#include <stdio.h>

#ifdef CORE_CM7
#include "stm32h745i/drivers/cmsis/core_cm7.h"
#else
#include "stm32h745i/drivers/cmsis/core_cm4.h"
#endif

// #include "device/usbd.h"

/*********************
 *      DEFINES
 *********************/
#define LCD_INSTANCE                (0)
#define LVGL_BUFFER_ADDR_AT_SDRAM   (0xD007F810)
#define LVGL_BUFFER_2_ADDR_AT_SDRAM (0xD00FF020)

/* Cache line size for STM32H7 */
#define CACHE_LINE_SIZE             (32)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void disp_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
static uint8_t CopyImageToLcdFrameBuffer(void *pSrc, void *pDst, uint32_t xSize, uint32_t ySize);
static void clean_dcache_by_addr(void *addr, uint32_t size);

/**********************
 *  STATIC VARIABLES
 **********************/

static lv_display_t *display = NULL;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * @brief Initialize LCD for LVGL v9
 * @note This initializes the LCD hardware including LTDC, which shares PLL3 with USB.
 *       PLL3 configuration in MX_LTDC_ClockConfig has been modified to preserve
 *       the USB 48MHz clock on PLL3Q while providing ~9.6MHz for LTDC on PLL3R.
 */
void LCD_init(void)
{
    /* There is only one display on STM32 */
    if (display != NULL) {
      abort();
    }
    /* Initialize SDRAM for LCD frame buffers */
    BSP_SDRAM_Init(0);
    // SAFE_PRINTF("[CM7]:\tLCD_init(): BSP_SDRAM_Init() returned.\r\n");
    /* Initialize LCD hardware (LTDC, DMA2D, I2C4 for touchscreen) */
    BSP_LCD_Init(LCD_INSTANCE, LCD_ORIENTATION_LANDSCAPE);
    BSP_LCD_SetBrightness(LCD_INSTANCE, 100);
    BSP_LCD_DisplayOn(LCD_INSTANCE);

    /* Create LVGL display object */
    display = lv_display_create(Lcd_Ctx[LCD_INSTANCE].XSize, Lcd_Ctx[LCD_INSTANCE].YSize);
    if (display == NULL)
        abort();

    /* Set buffers in SDRAM with proper cache alignment
     * Using double buffering to avoid tearing.
     * Size by the colour format actually used (ARGB8888, 4 bytes/pixel), not
     * sizeof(lv_color_t), which is 3 bytes (RGB888) in LVGL v9 and would make
     * each buffer only 204 of the 272 rows. */
    lv_display_set_buffers(display,
                          (void*)LVGL_BUFFER_ADDR_AT_SDRAM,
                          (void*)LVGL_BUFFER_2_ADDR_AT_SDRAM,
                          Lcd_Ctx[LCD_INSTANCE].XSize * Lcd_Ctx[LCD_INSTANCE].YSize
                            * lv_color_format_get_size(LV_COLOR_FORMAT_ARGB8888),
                          LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Set the flush callback */
    lv_display_set_flush_cb(display, disp_flush_cb);

    /* Set color format to ARGB8888 to match hardware */
    lv_display_set_color_format(display, LV_COLOR_FORMAT_ARGB8888);
}

/**
 * @brief Enable LCD display output
 * @note Call this AFTER USB enumeration is complete to avoid bus contention
 */
void LCD_enable(void)
{
    BSP_LCD_DisplayOn(LCD_INSTANCE);
}

/**
 * @brief Disable LCD display output
 * @note Stops LTDC from accessing SDRAM, reducing AHB bus traffic
 */
void LCD_disable(void)
{
    BSP_LCD_DisplayOff(LCD_INSTANCE);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/**
 * @brief Flush callback for LVGL v9
 * @note This function handles cache coherency issues specific to STM32H745
 */
static void disp_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    /* Validate area bounds */
    if (area->x2 < 0 || area->y2 < 0 ||
        area->x1 > (int32_t)(Lcd_Ctx[LCD_INSTANCE].XSize - 1) ||
        area->y1 > (int32_t)(Lcd_Ctx[LCD_INSTANCE].YSize - 1))
    {
        lv_display_flush_ready(disp);
        return;
    }

    /* Calculate area size for cache operations */
    uint32_t width = lv_area_get_width(area);
    uint32_t height = lv_area_get_height(area);
    /* Whole rendered area (partial mode: px_map is contiguous, width * height pixels).
     * Note lv_color_format_get_size() is bytes per *pixel*, not per area. */
    uint32_t buffer_size = width * height * lv_color_format_get_size(lv_display_get_color_format(disp));

    /* Clean D-Cache for the source buffer to ensure DMA2D reads correct data
     * This is critical to prevent smearing artifacts on STM32H745 */
    clean_dcache_by_addr((void*)px_map, buffer_size);

    /* Calculate destination address in framebuffer */
    uint32_t fb_address = hlcd_ltdc.LayerCfg[Lcd_Ctx[LCD_INSTANCE].ActiveLayer].FBStartAdress
                         + (((Lcd_Ctx[LCD_INSTANCE].XSize * area->y1) + area->x1)
                         * Lcd_Ctx[LCD_INSTANCE].BppFactor);

    /* Copy buffer to framebuffer using DMA2D */
    CopyImageToLcdFrameBuffer((void*)px_map, (void*)fb_address, width, height);

    /* Clean D-Cache for destination framebuffer region
     * This ensures the LTDC peripheral sees the updated data */
    /*
     * Commented out because:
     * - The data never passes through the CPU's cache. The DMA2D writes straight to the framebuffer in SDRAM,
     *   and the LTDC reads straight from SDRAM. A cache clean only writes the CPU's own pending changes back to memory.
     * - There's nothing to write back. The CPU never writes to the framebuffer, so it has no pending changes there.
     */
    // uint32_t fb_line_size = Lcd_Ctx[LCD_INSTANCE].XSize * Lcd_Ctx[LCD_INSTANCE].BppFactor;
    // for (uint32_t y = 0; y < height; y++)
    // {
    //     void *line_addr = (void*)(fb_address + y * fb_line_size);
    //     clean_dcache_by_addr(line_addr, width * Lcd_Ctx[LCD_INSTANCE].BppFactor);
    // }

    /* Notify LVGL that flushing is complete */
    lv_display_flush_ready(disp);
}

/**
 * @brief Clean D-Cache for specific address range
 * @note This is more efficient than full cache clean and prevents smearing
 */
static void clean_dcache_by_addr(void *addr, uint32_t size)
{
    /* Align address to cache line boundary */
    uint32_t aligned_addr = (uint32_t)addr & ~(CACHE_LINE_SIZE - 1);
    uint32_t aligned_size = size + ((uint32_t)addr - aligned_addr);

    /* Round up size to cache line boundary */
    aligned_size = (aligned_size + CACHE_LINE_SIZE - 1) & ~(CACHE_LINE_SIZE - 1);

    /* Clean D-Cache for the specified region */
    SCB_CleanDCache_by_Addr((uint32_t*)aligned_addr, aligned_size);
}

/**
 * @brief Copy to LCD frame buffer using DMA2D
 * @param pSrc: Pointer to source buffer
 * @param pDst: Pointer to destination buffer (LCD framebuffer)
 * @param xSize: Buffer width in pixels
 * @param ySize: Buffer height in pixels
 * @retval LCD Status: BSP_ERROR_NONE or BSP_ERROR_BUS_DMA_FAILURE
 */
static uint8_t CopyImageToLcdFrameBuffer(void *pSrc, void *pDst, uint32_t xSize, uint32_t ySize)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    uint8_t lcd_status;

    /* Configure DMA2D for memory-to-memory with pixel format conversion */
    hlcd_dma2d.Init.Mode = DMA2D_M2M_PFC;
    hlcd_dma2d.Init.ColorMode = DMA2D_OUTPUT_ARGB8888;
    hlcd_dma2d.Init.AlphaInverted = DMA2D_REGULAR_ALPHA;
    hlcd_dma2d.Init.RedBlueSwap = DMA2D_RB_REGULAR;

    /* Set output offset to handle non-full-width transfers */
    hlcd_dma2d.Init.OutputOffset = LCD_DEFAULT_WIDTH - xSize;

    hlcd_dma2d.Instance = DMA2D;

    /* Foreground (input) layer. HAL_DMA2D_Init() does not touch FGPFCCR/FGOR,
     * and LVGL's DMA2D draw unit (LV_USE_DRAW_DMA2D) writes those registers
     * directly. After a translucent fill it leaves FG = A8 with "replace
     * alpha" = fill opa and FGCOLR = fill colour, so without this the copy
     * below would output a solid translucent block instead of px_map. */
    hlcd_dma2d.LayerCfg[1].InputOffset = 0;
    hlcd_dma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_ARGB8888;
    hlcd_dma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
    hlcd_dma2d.LayerCfg[1].InputAlpha = 0xFF;
    hlcd_dma2d.LayerCfg[1].AlphaInverted = DMA2D_REGULAR_ALPHA;
    hlcd_dma2d.LayerCfg[1].RedBlueSwap = DMA2D_RB_REGULAR;
    hlcd_dma2d.LayerCfg[1].ChromaSubSampling = DMA2D_NO_CSS;

    /* Initialize and start DMA2D transfer */
    if (HAL_DMA2D_Init(&hlcd_dma2d) == HAL_OK &&
        HAL_DMA2D_ConfigLayer(&hlcd_dma2d, 1) == HAL_OK)
    {
        /* LVGL's DMA2D draw unit (polling mode) waits on CR.START and never
         * clears ISR.TCIF, so after any LVGL fill the transfer-complete flag is
         * still set. HAL_DMA2D_PollForTransfer() waits on TCIF, so without this
         * it returns at once while the copy is still running; LVGL's next fill
         * is then ignored by the busy DMA2D and that area stays unpainted
         * (the "black band"). */
        __HAL_DMA2D_CLEAR_FLAG(&hlcd_dma2d, DMA2D_FLAG_TC | DMA2D_FLAG_TE | DMA2D_FLAG_CE);

        if (HAL_DMA2D_Start(&hlcd_dma2d, (uint32_t)pSrc, (uint32_t)pDst, xSize, ySize) == HAL_OK)
        {
            /* Wait for DMA2D transfer to complete */
            hal_status = HAL_DMA2D_PollForTransfer(&hlcd_dma2d, 20);
            if (hal_status != HAL_OK)
            {
                /* Never return with the DMA2D still busy: LVGL would start
                 * its next fill on it and the fill would be lost. */
                HAL_DMA2D_Abort(&hlcd_dma2d);
            }
            lcd_status = (hal_status == HAL_OK) ? BSP_ERROR_NONE : BSP_ERROR_BUS_DMA_FAILURE;
        }
        else
        {
            lcd_status = BSP_ERROR_BUS_DMA_FAILURE;
        }
    }
    else
    {
        lcd_status = BSP_ERROR_BUS_DMA_FAILURE;
    }

    return lcd_status;
}
