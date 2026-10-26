#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

static SemaphoreHandle_t sem;

void taskPriorityOne(__unused void *params){

}

void taskPriorityTwo(__unused void *params){

}

void taskPriorityThree(__unused void *params){

}


void supervisor(__unused void *params){
    sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sem)
    xTaskCreateX()
    xTaskCreateX()
    xTaskCreateX()
}

int main(){
    stdio_init_all();
    xTaskCreateX(supervisor,
                )
    vTask
    return 0;
}