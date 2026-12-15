#include <stdio.h>
#include <pico/stdlib.h>
#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <unity.h>
#include "unity_config.h"

void setUp(void) {}

void tearDown(void) {}

volatile int count1, count2;

void busy_busy(void *args) {
    volatile int *count = args;
    for (;;) (*count)++;
}

void busy_yield(void *args) {
    volatile int *count = args;
    for (;;) { (*count)++; taskYIELD(); }
}

// Two equal-priority tasks: both should get to run.
void test_busy_busy(void)
{
    count1 = count2 = 0;
    TaskHandle_t a, b;
    xTaskCreate(busy_busy, "a", 1024, (void *)&count1, tskIDLE_PRIORITY + 1, &a);
    xTaskCreate(busy_busy, "b", 1024, (void *)&count2, tskIDLE_PRIORITY + 1, &b);
    vTaskDelay(1000);
    vTaskDelete(a);
    vTaskDelete(b);
    TEST_ASSERT_TRUE_MESSAGE(count1 > 0, "task a never ran");
    TEST_ASSERT_TRUE_MESSAGE(count2 > 0, "task b never ran");
}

void test_busy_yield(void)
{
    count1 = count2 = 0;
    TaskHandle_t a, b;
    xTaskCreate(busy_yield, "a", 1024, (void *)&count1, tskIDLE_PRIORITY + 1, &a);
    xTaskCreate(busy_yield, "b", 1024, (void *)&count2, tskIDLE_PRIORITY + 1, &b);
    vTaskDelay(1000);
    vTaskDelete(a);
    vTaskDelete(b);
    TEST_ASSERT_TRUE_MESSAGE(count1 > 0, "task a never ran");
    TEST_ASSERT_TRUE_MESSAGE(count2 > 0, "task b never ran");
}

// Priority inversion: low holds the semaphore, med hogs the CPU, so high never gets it.
SemaphoreHandle_t sem;
volatile int high_got_sem;

void low_task(void *args) {
    xSemaphoreTake(sem, portMAX_DELAY);
    busy_wait_us(500000);          // holds the semaphore for 0.5 s of CPU time
    xSemaphoreGive(sem);
    vTaskSuspend(NULL);
}

void med_task(void *args) {
    vTaskDelay(200);
    for (;;);                      // never blocks, starves low
}

void high_task(void *args) {
    vTaskDelay(100);               // delay start so low takes the semaphore first
    xSemaphoreTake(sem, portMAX_DELAY);
    high_got_sem = 1;
    xSemaphoreGive(sem);
    vTaskSuspend(NULL);
}

void test_priority_inversion(void)
{
    high_got_sem = 0;
    sem = xSemaphoreCreateBinary();
    xSemaphoreGive(sem);
    TaskHandle_t l, m, h;
    xTaskCreate(low_task,  "low",  1024, NULL, tskIDLE_PRIORITY + 1, &l);
    xTaskCreate(med_task,  "med",  1024, NULL, tskIDLE_PRIORITY + 2, &m);
    xTaskCreate(high_task, "high", 1024, NULL, tskIDLE_PRIORITY + 3, &h);
    vTaskDelay(2000);
    vTaskDelete(l);
    vTaskDelete(m);
    vTaskDelete(h);
    vSemaphoreDelete(sem);
    TEST_ASSERT_FALSE_MESSAGE(high_got_sem, "high got the semaphore, no inversion");
}

void runner(void *args)
{
    sleep_ms(5000); // Give time for TTY to attach.
    while (1) {
        printf("Start tests\n");
        UNITY_BEGIN();
        RUN_TEST(test_busy_busy);
        RUN_TEST(test_busy_yield);
        RUN_TEST(test_priority_inversion);
        UNITY_END();
        sleep_ms(5000);
    }
}

int main (void)
{
    stdio_init_all();
    xTaskCreate(runner, "runner", 2048, NULL, tskIDLE_PRIORITY + 5, NULL);
    vTaskStartScheduler();
}
