/**
 * Lab 6, Activity 0: induce priority inversion.
 */

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "pico/stdlib.h"

#define SUPERVISOR_PRIORITY ( tskIDLE_PRIORITY + 4UL )
#define HIGH_PRIORITY       ( tskIDLE_PRIORITY + 3UL )
#define MED_PRIORITY        ( tskIDLE_PRIORITY + 2UL )
#define LOW_PRIORITY        ( tskIDLE_PRIORITY + 1UL )
#define TASK_STACK_SIZE     ( configMINIMAL_STACK_SIZE * 2 )

#define LOW_WORK_MS     1000
#define HIGH_DELAY_MS   100
#define MED_DELAY_MS    200
#define MED_WORK_MS     3000

static SemaphoreHandle_t sem;

// Burn CPU without blocking, so only preemption can take the core away
static void busy_ms(uint32_t ms) {
    TickType_t start = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start) < pdMS_TO_TICKS(ms)) { }
}

void low_task(__unused void *params) {
    xSemaphoreTake(sem, portMAX_DELAY);
    printf("[%lu] LOW took sem\n", xTaskGetTickCount());
    busy_ms(LOW_WORK_MS);
    printf("[%lu] LOW giving sem\n", xTaskGetTickCount());
    xSemaphoreGive(sem);
    vTaskDelete(NULL);
}

void med_task(__unused void *params) {
    vTaskDelay(pdMS_TO_TICKS(MED_DELAY_MS));
    printf("[%lu] MED start spinning\n", xTaskGetTickCount());
    busy_ms(MED_WORK_MS);
    printf("[%lu] MED done\n", xTaskGetTickCount());
    vTaskDelete(NULL);
}

void high_task(__unused void *params) {
    vTaskDelay(pdMS_TO_TICKS(HIGH_DELAY_MS));
    printf("[%lu] HIGH wants sem\n", xTaskGetTickCount());
    xSemaphoreTake(sem, portMAX_DELAY);
    printf("[%lu] HIGH got sem\n", xTaskGetTickCount());
    xSemaphoreGive(sem);
    vTaskDelete(NULL);
}

void supervisor_task(__unused void *params) {
    sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sem);    // binary semaphores are created empty

    // Supervisor outranks all three, so none of them start until it blocks
    xTaskCreate(low_task, "Low", TASK_STACK_SIZE, NULL, LOW_PRIORITY, NULL);
    xTaskCreate(med_task, "Med", TASK_STACK_SIZE, NULL, MED_PRIORITY, NULL);
    xTaskCreate(high_task, "High", TASK_STACK_SIZE, NULL, HIGH_PRIORITY, NULL);

    while (true) vTaskDelay(portMAX_DELAY);
}

int main( void )
{
    stdio_init_all();
    xTaskCreate(supervisor_task, "Supervisor",
                TASK_STACK_SIZE, NULL, SUPERVISOR_PRIORITY, NULL);
    vTaskStartScheduler();
    return 0;
}
