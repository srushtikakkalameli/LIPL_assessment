#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>
#include <stdint.h>

// Structure to hold data to be sent in queue
typedef struct {
    uint8_t dataID;      // ID of the data
    int32_t DataValue;   // Value of the data
} Data_t;

// Queue and Task handles
QueueHandle_t Queue1;
TaskHandle_t TaskHandle_1;
TaskHandle_t TaskHandle_2;

// Global data to send
uint8_t G_DataID = 1;
int32_t G_DataValue = 0;

// Task1: Sends data to the queue periodically
void ExampleTask1(void *pV) {
    Data_t data;
    TickType_t lastWakeTime = xTaskGetTickCount();     // Store last wake time
    const TickType_t delay = pdMS_TO_TICKS(500);       // 500 ms delay

    while (1) {
        // Prepare data to send
        data.dataID = G_DataID;
        data.DataValue = G_DataValue;

        // Send data to queue (wait indefinitely if full)
        xQueueSend(Queue1, &data, portMAX_DELAY);
        printf("Sent → ID: %d, Value: %ld\n", data.dataID, data.DataValue);

        // Wait until next cycle
        vTaskDelayUntil(&lastWakeTime, delay);
    }
}

// Task2: Receives data from the queue and acts accordingly
void ExampleTask2(void *pV) {
    Data_t recv;
    UBaseType_t originalPriority = uxTaskPriorityGet(NULL);  // Store original priority

    while (1) {
        // Wait to receive data from queue
        if (xQueueReceive(Queue1, &recv, portMAX_DELAY)) {
            printf("Received → ID: %d, Value: %ld\n", recv.dataID, recv.DataValue);

            // Take action based on received data
            if (recv.dataID == 0) {
                printf("Deleting ExampleTask2 (dataID=0)\n");
                vTaskDelete(NULL); // Delete self
            } 
            else if (recv.dataID == 1) {
                if (recv.DataValue == 0) {
                    vTaskPrioritySet(NULL, originalPriority + 2); // Increase priority
                    printf("Priority increased\n");
                } 
                else if (recv.DataValue == 1) {
                    vTaskPrioritySet(NULL, originalPriority);     // Restore original priority
                    printf("Priority restored\n");
                } 
                else if (recv.DataValue == 2) {
                    printf("Deleting ExampleTask2 (DataValue=2)\n");
                    vTaskDelete(NULL); // Delete self
                }
            }
        }
    }
}

int main(void) {
    // Create a queue with 5 elements of type Data_t
    Queue1 = xQueueCreate(5, sizeof(Data_t));
    if (Queue1 == NULL) {
        printf("Queue creation failed!\n");
        return -1;
    }

    // Create Task1 with priority 1
    xTaskCreate(ExampleTask1, "Task1", 1000, NULL, 1, &TaskHandle_1);
    // Create Task2 with priority 2
    xTaskCreate(ExampleTask2, "Task2", 1000, NULL, 2, &TaskHandle_2);

    // Start the FreeRTOS scheduler
    vTaskStartScheduler();

    for (;;); // Should never reach here
}
