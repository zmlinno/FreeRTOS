#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f4xx.h"

/* CPU时钟与系统节拍 */
#define configCPU_CLOCK_HZ          (SystemCoreClock)
#define configTICK_RATE_HZ           1000
#define configTICK_TYPE_WIDTH_IN_BITS TICK_TYPE_WIDTH_32_BITS

/* 任务调度 */
#define configUSE_PREEMPTION         1
#define configUSE_TIME_SLICING       1
#define configMAX_PRIORITIES         5
#define configMAX_TASK_NAME_LEN      16
#define configMINIMAL_STACK_SIZE     128

/* 内存管理 */
#define configSUPPORT_DYNAMIC_ALLOCATION 1
#define configSUPPORT_STATIC_ALLOCATION  0
#define configTOTAL_HEAP_SIZE        (16 * 1024)

/* Hook函数 */
#define configUSE_IDLE_HOOK          0
#define configUSE_TICK_HOOK          0
#define configUSE_MALLOC_FAILED_HOOK 0
#define configCHECK_FOR_STACK_OVERFLOW 0

/* 任务同步与通信 */
#define configUSE_MUTEXES            1
#define configUSE_COUNTING_SEMAPHORES 1
#define configUSE_RECURSIVE_MUTEXES   1

/* 软件定时器 */
#define configUSE_TIMERS             0

/* 任务相关API */
#define INCLUDE_vTaskDelay           1
#define INCLUDE_xTaskDelayUntil      1
#define INCLUDE_vTaskDelete          1
#define INCLUDE_vTaskSuspend         1
#define INCLUDE_xTaskGetSchedulerState 1

/* 中断优先级 */
#define configPRIO_BITS              4

#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY 15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

#define configKERNEL_INTERRUPT_PRIORITY \
    (15 << (8 - configPRIO_BITS))

#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (5 << (8 - configPRIO_BITS))

/* Cortex-M4 中断映射 */
#define vPortSVCHandler              SVC_Handler
#define xPortPendSVHandler           PendSV_Handler

#endif