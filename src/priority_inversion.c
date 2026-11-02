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


// Activity 0 predictions: Priority of medium task blocks low task
//                          from finishing so when high tries to run
//                          it stalls on the semaphore.

// Activity 1 prediction: Mutex adds priority inheritance and allows the
//                        the high task to continue the low task until it can run.
void high_priority_task(__unused void *params){
    printf("High trying to run");
    
    if(xSemaphoreTake(sem, (TickType_t)10000) == pdTRUE)
    {
        printf("High Priority Task is now running\n");
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 1000 ms, 1000 clock ticks, a whole second
        xSemaphoreGive(sem);
        printf("High Priority Done.\n");
    }
    else
    {
        printf("High Priority task did not run.\n");
    }
    while(1)
    {
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

void med_priority_task(__unused void *params){
    printf("Med trying to run");
    //low_priority_task(void *params);
    while(1){
        // empty loop
    }
}

void low_priority_task(__unused void *params){
    printf("Low trying to run");
    // Try to take semaphore wait 10 ticks then try again
    if(xSemaphoreTake(sem, (TickType_t)10) == pdTRUE)
    {
        printf("Low Priority Task is now running with semaphore\n");
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 1000 ms, 1000 clock ticks, a whole second
        xSemaphoreGive(sem);
        printf("Low Priority Done.\n");
    }
    else
    {
        printf("Low Priority task did not run.\n");
    }
    while(1)
    {
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}


void supervisor(__unused void *params){
    

    xTaskCreate(low_priority_task, "Low", PRIORITY_TASK_STACK_SIZE, NULL, LOW_PRIORITY_TASK_PRIORITY, NULL);
    vTaskDelay(500 / portTICK_PERIOD_MS);

    xTaskCreate(med_priority_task, "Med", PRIORITY_TASK_STACK_SIZE, NULL, MED_PRIORITY_TASK_PRIORITY, NULL);

    xTaskCreate(high_priority_task, "High", PRIORITY_TASK_STACK_SIZE, NULL, HIGH_PRIORITY_TASK_PRIORITY, NULL);

    while(1){
        taskYIELD();
    }
}

int main(){
    stdio_init_all();
    sleep_ms(5000); // wait for tty

    sem = xSemaphoreCreateMutex();
    xSemaphoreGive(sem);


    xTaskCreate(supervisor, "Super", MAIN_TASK_STACK_SIZE,
        NULL, MAIN_TASK_PRIORITY, NULL);

    vTaskStartScheduler();

    return 0;
}