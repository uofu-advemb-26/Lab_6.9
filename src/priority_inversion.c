

static SemaphoreHandle_t sem;


void supervisor(void *param){
    sem = xSemaphoreCreateBinary();
}

int main(){
    stdio_init_all();
    xTaskCreateX(supervisor, )
    vTask
    return 0;
}