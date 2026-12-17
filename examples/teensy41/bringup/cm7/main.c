/*
 * Teensy 4.1 bring-up: one FreeRTOS task blinks the LED on pin 13, another
 * prints a heartbeat on LPUART6 (pins 0/1, 115200 8N1).
 *
 * What a result tells you:
 *   LED blinks at 1 Hz + console output  -> boot header, clocks, FreeRTOS, UART all good
 *   LED blinks, no console               -> check UART wiring (TX1 = pin 1 -> adapter RX)
 *   LED solid on                         -> FreeRTOS assert / hook trap (see below)
 *   LED fast flicker                     -> HardFault
 *   LED never lights                     -> didn't boot: FCB/IVT, linker, or clocks
 */
#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"

static void blink_task(void *arg)
{
    (void)arg;
    TickType_t last = xTaskGetTickCount();
    for (;;)
    {
        BOARD_LedToggle();
        vTaskDelayUntil(&last, pdMS_TO_TICKS(500));
    }
}

static void hello_task(void *arg)
{
    (void)arg;
    uint32_t n = 0;
    for (;;)
    {
        PRINTF("teensy41 bring-up: tick %lu, core %lu Hz, free heap %u\r\n",
               (unsigned long)n++, (unsigned long)SystemCoreClock, (unsigned)xPortGetFreeHeapSize());
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    BOARD_InitHardware();
    PRINTF("\r\nteensy41 bring-up: MCUXpresso SDK + FreeRTOS %s\r\n", tskKERNEL_VERSION_NUMBER);

    xTaskCreate(blink_task, "blink", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2, NULL);
    xTaskCreate(hello_task, "hello", configMINIMAL_STACK_SIZE * 4, NULL, tskIDLE_PRIORITY + 1, NULL);
    vTaskStartScheduler();

    for (;;)
    {
    }
}

/* ---- Fault indication (no debugger on Teensy) ---- */

static void trap_led_solid(void)
{
    __disable_irq();
    BOARD_LedWrite(1);
    for (;;)
    {
    }
}

void vAssertCalled(const char *file, int line)
{
    (void)file;
    (void)line;
    trap_led_solid();
}

void vApplicationMallocFailedHook(void)
{
    trap_led_solid();
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    (void)name;
    trap_led_solid();
}

void HardFault_Handler(void)
{
    for (;;)
    {
        BOARD_LedToggle();
        for (volatile uint32_t i = 0; i < 2000000U; i++)
        {
        }
    }
}
