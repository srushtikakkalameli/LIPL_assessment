Problem Statement 1 – FreeRTOS Task and Queue Example
====================================================

Overview:
---------
This project demonstrates a simple FreeRTOS application using two tasks
communicating via a queue. The example shows how tasks can send and
receive structured data and manipulate task priorities.

Files:
------
1. main.c       : Contains the implementation of the FreeRTOS tasks and queue.

Description:
------------
- ExampleTask1:
    - Sends a Data_t structure to a queue every 500 ms.
    - Data_t contains two members:
        - dataID (uint8_t)
        - DataValue (int32_t)
    - Prints sent data to console.

- ExampleTask2:
    - Receives Data_t structures from the queue.
    - Prints received data to console.
    - Performs actions based on dataID and DataValue:
        - If dataID == 0 : Deletes itself.
        - If dataID == 1 :
            - DataValue == 0 : Increases its priority.
            - DataValue == 1 : Restores original priority.
            - DataValue == 2 : Deletes itself.

Queue:
------
- A FreeRTOS queue (Queue1) of length 5 is used to exchange Data_t structures
  between the two tasks.

Assumptions:
------------
- G_DataID initialized to 1.
- G_DataValue initialized to 0.
- Queue creation is successful.

Usage:
------
- Compile and run using a FreeRTOS-supported toolchain (e.g., GCC with POSIX
  or embedded target).
- Observe console outputs to verify task communication and priority changes.

Notes:
------
- Tasks demonstrate basic inter-task communication using queues.
- Priority manipulation shows dynamic task scheduling in FreeRTOS.
- No external dependencies besides FreeRTOS kernel headers.
