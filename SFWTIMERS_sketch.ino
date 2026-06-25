#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <timers.h>


#define BUTTON_PIN  PA0
#define LED_PIN     PA5    


TimerHandle_t xPeriodicTimer = NULL;
TimerHandle_t xOneShotTimer = NULL;


void vPeriodicTimerCallback(TimerHandle_t xTimer) {
    Serial.println("periodic timer running");
}


void vOneShotTimerCallback(TimerHandle_t xTimer) {
    Serial.println("OST expired");
    digitalWrite(LED_PIN, LOW);
}


void vButtonTask(void *pvParameters) {
    if (xPeriodicTimer != NULL) {
        xTimerStart(xPeriodicTimer, 0);
    }


    for (;;) {
        if (digitalRead(BUTTON_PIN) == LOW) {
            Serial.println("Button clicked");
            digitalWrite(LED_PIN, HIGH);
           
            if (xOneShotTimer != NULL) {
                xTimerStart(xOneShotTimer, 0);
            }
           
            }
            while(digitalRead(BUTTON_PIN) == LOW) {
                vTaskDelay(pdMS_TO_TICKS(20));
            }
        }


        vTaskDelay(pdMS_TO_TICKS(20));
    }




void setup() {
    Serial.begin(115200);
    while(!Serial);


    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);


    xPeriodicTimer = xTimerCreate(
        "PeriodicTimer",
        pdMS_TO_TICKS(2000),
        pdTRUE,
        (void *)0,
        vPeriodicTimerCallback
    );


    xOneShotTimer = xTimerCreate(
        "OneShotTimer",
        pdMS_TO_TICKS(5000),  
        pdFALSE,
        (void *)1,
        vOneShotTimerCallback
    );


    xTaskCreate(
        vButtonTask,
        "ButtonTask",
        128,
        NULL,
        1,
        NULL
    );


    vTaskStartScheduler();
    while(1);
}


void loop() {
    // Left empty intentionally
}
