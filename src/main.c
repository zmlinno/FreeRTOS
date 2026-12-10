#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
QueueHandle_t MotorQueue = NULL;
TaskHandle_t Task2_Handle = NULL;

/* FreeRTOS 系统节拍处理函数 */
extern void xPortSysTickHandler(void);

/* LED 初始化 */
void LED_Init(void)
{
    __HAL_RCC_GPIOF_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    //HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOF,GPIO_PIN_6|GPIO_PIN_7,GPIO_PIN_SET);
}

/* 创建 LED 任务函数 */
void LED_Task1(void *pvParameters)
{
    while (1)
    {
       // HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_6);

        vTaskDelay(pdMS_TO_TICKS(5000));
        vTaskSuspend(Task2_Handle);
        HAL_GPIO_WritePin(GPIOF,GPIO_PIN_6,GPIO_PIN_RESET);

        vTaskDelay(pdMS_TO_TICKS(5000));
        vTaskResume(Task2_Handle);
        HAL_GPIO_WritePin(GPIOF,GPIO_PIN_6,GPIO_PIN_SET);
    }
}

void LED_Task2(void* pvParameters)
{
    while(1)
    {
        HAL_GPIO_TogglePin(GPIOF,GPIO_PIN_7);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void Task1(void* pvParameters)
{
    int motor = 0;

    while(1)
    {
        motor = 1;
        xQueueSend(MotorQueue,&motor,portMAX_DELAY);

        vTaskDelay(pdMS_TO_TICKS(1000));

        motor = 0;

        xQueueSend(MotorQueue,&motor,portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(1000));

    }
}


void Task2(void* pvParameters)
{
    int motor;

    while(1)
    {
        if(xQueueReceive(MotorQueue,&motor,portMAX_DELAY) == pdPASS)
        {
            if(motor == 1)
            {
                HAL_GPIO_WritePin(GPIOF,GPIO_PIN_7,GPIO_PIN_RESET);
            }
            else
            {
                HAL_GPIO_WritePin(GPIOF,GPIO_PIN_7,GPIO_PIN_SET);
            }
        }
    }
}
/* 系统节拍中断 */
void SysTick_Handler(void)
{
    HAL_IncTick();

    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        xPortSysTickHandler();
    }
}

/* 主函数 */
int main(void)
{
    HAL_Init();

    LED_Init();

    //xTaskCreate(LED_Task1,"Task1",128,NULL,3,NULL);

    //xTaskCreate(LED_Task2,"Task2",128,NULL,1,&Task2_Handle);

    //创建任务之前 - 队列
    MotorQueue = xQueueCreate(5,sizeof(int));

    if(MotorQueue == NULL)
    {
        while(1){}
    }

    if(xTaskCreate(Task1,"Task1",128,NULL,1,NULL) != pdPASS)
    {
        while(1){}
    }
    if(xTaskCreate(Task2,"Task2",128,NULL,2,NULL) != pdPASS)
    {
        while(1){}
    }

    //启动任务调度器
    vTaskStartScheduler();

    while (1)
    {
    }
}