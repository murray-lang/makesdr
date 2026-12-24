/*
 * FreeRTOS configuration for Teensy 4.1 bring-up (i.MX RT1062, Cortex-M7, upstream
 * kernel, GCC/ARM_CM4F port as used by NXP's SDK). Follows makesdr's STM32 CM7
 * config where it matters, with NXP's evkbmimxrt1060 FreeRTOSConfigBoard.h for
 * the interrupt priority setup.
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#if defined(__ICCARM__) || defined(__CC_ARM) || defined(__ARMCC_VERSION) || defined(__GNUC__)
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
extern uint32_t SystemCoreClock;
#ifdef __cplusplus
}
#endif
#endif

#define configENABLE_FPU                        1
#define configENABLE_MPU                        0

#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCPU_CLOCK_HZ                      (SystemCoreClock)
#define configTICK_RATE_HZ                      ((TickType_t)1000)
#define configMAX_PRIORITIES                    56
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configMINIMAL_STACK_SIZE                ((uint16_t)128)
#define configTOTAL_HEAP_SIZE                   ((size_t)(64 * 1024))
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configSUPPORT_STATIC_ALLOCATION         1
#define configKERNEL_PROVIDED_STATIC_MEMORY     1
#define configMAX_TASK_NAME_LEN                 (16)
#define configUSE_TRACE_FACILITY                1
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               8
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configUSE_MALLOC_FAILED_HOOK            1
#define configUSE_APPLICATION_TASK_TAG          0
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   2
#define configGENERATE_RUN_TIME_STATS           1
/* In CPU cycles, from the DWT's 32-bit counter. It wraps every 7 s, so only use differences. */
#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS()              \
    do {                                                      \
        *(volatile uint32_t *)0xE000EDFCU |= 1U << 24; /* DEMCR.TRCENA */ \
        *(volatile uint32_t *)0xE0001000U |= 1U;       /* DWT_CTRL.CYCCNTENA */ \
    } while (0)
#define portGET_RUN_TIME_COUNTER_VALUE()        (*(volatile uint32_t *)0xE0001004U)
#define configUSE_STATS_FORMATTING_FUNCTIONS    1
#define configMESSAGE_BUFFER_LENGTH_TYPE        size_t
#define configUSE_CO_ROUTINES                   0

#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               (2)
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            (configMINIMAL_STACK_SIZE * 2)

#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_xTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_xQueueGetMutexHolder            1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTaskGetIdleTaskHandle          1
#define INCLUDE_xTaskGetHandle                  1

/* Interrupt priorities. RT1062 implements 4 priority bits. */
#ifdef __NVIC_PRIO_BITS
#define configPRIO_BITS __NVIC_PRIO_BITS
#else
#define configPRIO_BITS 4
#endif
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      ((1U << (configPRIO_BITS)) - 1)
/* ISRs that call FreeRTOS ...FromISR() APIs must have priority numerically >= this. */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 2
#define configKERNEL_INTERRUPT_PRIORITY     (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

#ifdef __cplusplus
extern "C"
#endif
void vAssertCalled(const char *file, int line);
#define configASSERT(x)                      \
    if ((x) == 0)                            \
    {                                        \
        vAssertCalled(__FILE__, __LINE__);   \
    }

/* Map the port's handlers onto the CMSIS vector names in the SDK startup file. */
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#endif /* FREERTOS_CONFIG_H */
