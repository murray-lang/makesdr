#include <time/Timestamp.h>

#include "FreeRTOS.h"
#include "task.h"

/** Milliseconds. From tasks and interrupts. */
Timestamp now()
{
  static_assert(configTICK_RATE_HZ == 1000);
  return xTaskGetTickCountFromISR(); // only reads the count, so it suits tasks too
}
