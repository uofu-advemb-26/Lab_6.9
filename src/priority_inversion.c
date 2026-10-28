#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"
#include <semphr.h>

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

static SemaphoreHandle_t sem;

#define MAIN_TASK_PRIORITY(tskIDLE_PRIORITY + 4UL) // 4 levels above lowest priority
#define HIGH_PRIORITY_TASK_PRIORITY(tskIDLE_PRIORITY + 3UL)
#define MED_PRIORITY_TASK_PRIORITY(tskIDLE_PRIORITY + 2UL)
#define LOW_PRIORITY_TASK_PRIORITY(tskIDLE_PRIORITY + 1UL)
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define PRIORITY_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
// Activity 0: It would be able to grab it
void high_priority_task(__unused void *params){
    printf("High trying to run");
    
    if(xSemaphoreTake(sem, (tickType_t)10000) == pdTRUE)
    {
        printf("High Priority Task is now running"\n);
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 1000 ms, 1000 clock ticks, a whole second
        xSempagoreGive(sem);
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

void medium_priority_task(__unused void *params){
    printf("Med trying to run");
    low_priority_task(void *params);
    while(1){

    }
}

void low_priority_task(__unused void *params){
    printf("Low trying to run");
    
    if(xSemaphoreTake(sem, (tickType_t)10) == pdTRUE)
    {
        printf("Low Priority Task is now running"\n);
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 1000 ms, 1000 clock ticks, a whole second
        xSempagoreGive(sem);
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
    sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sem);

    xTaskCreateX(low_priority_task, "Low", PRIORITY_TASK_STACK_SIZE, NULL, LOW_PRIORITY_TASK_PRIORITY, NULL)
    xTaskCreateX(med_priority_task, "Med", PRIORITY_TASK_STACK_SIZE, NULL, MED_PRIORITY_TASK_PRIORITY, NULL)
    xTaskCreateX(high_priority_task, "High", PRIORITY_TASK_STACK_SIZE, NULL, HIGH_PRIORITY_TASK_PRIORITY, NULL)

    
}

int main(){
    stdio_init_all();
    xTaskCreateX(supervisor,

                )
    vTask
    return 0;
}