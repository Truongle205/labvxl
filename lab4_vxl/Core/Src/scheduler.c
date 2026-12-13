#include "main.h"
#include "scheduler.h"
#include "stm32f1xx_hal.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static volatile uint32_t sys_time = 0;
static volatile uint32_t sys_tick = 0;

void SCH_Init(void)
{
    sys_time = 0;
    sys_tick = 0;

    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++)
    {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
    }
}


uint32_t SCH_Add_Task(void (*pFunction)(void),
                      uint32_t DELAY,
                      uint32_t PERIOD)
{
    if (pFunction == 0 ||
        DELAY > INT32_MAX ||
        PERIOD > INT32_MAX)
        return SCH_INVALID_ID;

    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++)
    {
        if (SCH_tasks_G[i].pTask == 0)
        {
            SCH_tasks_G[i].Delay = sys_tick + DELAY;
            SCH_tasks_G[i].Period = PERIOD;
            SCH_tasks_G[i].RunMe = 0;
            SCH_tasks_G[i].pTask = pFunction;

            return i;
        }
    }

    return SCH_INVALID_ID;
}

void SCH_Update(void)
{
    sys_tick++;
    sys_time += TICK;
}

void SCH_Dispatch_Tasks(void)
{
    uint32_t selected = SCH_INVALID_ID;
    uint32_t now = sys_tick;

    // Find the earliest task that is due.
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++)
    {
        if (SCH_tasks_G[i].pTask == 0)
            continue;

        if ((int32_t)(now - SCH_tasks_G[i].Delay) >= 0)
        {
            if (selected == SCH_INVALID_ID ||
                (int32_t)(SCH_tasks_G[i].Delay -
                SCH_tasks_G[selected].Delay) < 0)
            {
                selected = i;
            }
        }
    }

    if (selected == SCH_INVALID_ID)
        return;

    void (*task)(void) = SCH_tasks_G[selected].pTask;

    if (SCH_tasks_G[selected].Period == 0)
    {
        SCH_Delete_Task(selected);
    }
    else
    {
        SCH_tasks_G[selected].Delay +=
            SCH_tasks_G[selected].Period;
    }

    task();
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    if (taskID >= SCH_MAX_TASKS)
        return 0;

    if (SCH_tasks_G[taskID].pTask == 0)
        return 0;

    SCH_tasks_G[taskID].pTask = 0;
    SCH_tasks_G[taskID].Delay = 0;
    SCH_tasks_G[taskID].Period = 0;
    SCH_tasks_G[taskID].RunMe = 0;

    return 1;
}

uint32_t get_time(void)
{
    return sys_time;
}
