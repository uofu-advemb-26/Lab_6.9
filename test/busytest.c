#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"
#include <semphr.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

static SemaphoreHandle_t sem;

#define MAIN_TASK_PRIORITY (tskIDLE_PRIORITY + 4UL) // 4 levels above lowest priority
#define HIGH_PRIORITY_TASK_PRIORITY (tskIDLE_PRIORITY + 3UL)
#define MED_PRIORITY_TASK_PRIORITY (tskIDLE_PRIORITY + 2UL)
#define LOW_PRIORITY_TASK_PRIORITY (tskIDLE_PRIORITY + 1UL)
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define PRIORITY_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

void busy_busy(void)
{
    for (int i = 0; ; i++);
}

void busy_yield(void)
{
    for (int i = 0; ; i++) 
    {
        taskYIELD(); // Built in for pico
    }
}

void thread1(__unused void *params){
    

    xTaskCreate(low_priority_task, "Low", PRIORITY_TASK_STACK_SIZE, NULL, LOW_PRIORITY_TASK_PRIORITY, NULL);
    vTaskDelay(500 / portTICK_PERIOD_MS);

    while(1){
        taskYIELD();
    }
}

void thread2(__unused void *params){
    

    xTaskCreate(low_priority_task, "Low", PRIORITY_TASK_STACK_SIZE, NULL, LOW_PRIORITY_TASK_PRIORITY, NULL);
    vTaskDelay(500 / portTICK_PERIOD_MS);

    while(1){
        taskYIELD();
    }
}

int main(){
    stdio_init_all();
    sleep_ms(5000); // wait for tty

    sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sem);


    xTaskCreate(thread1, "ThreadOne", MAIN_TASK_STACK_SIZE,
        NULL, MAIN_TASK_PRIORITY, NULL);
    
    xTaskCreate(thread2, "ThreadTwo", MAIN_TASK_STACK_SIZE,
        NULL, MAIN_TASK_PRIORITY, NULL);

    vTaskStartScheduler();

    return 0;
}