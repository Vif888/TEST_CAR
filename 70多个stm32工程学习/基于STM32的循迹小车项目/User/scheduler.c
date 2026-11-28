#include "scheduler.h"
#include "control.h"

typedef struct
{
	volatile u16 cnt_10ms;
	volatile u8 check_flag;
} loop_ctrl_t;

static loop_ctrl_t loop;

void Loop_Init(void)
{
	loop.cnt_10ms = 0;
	loop.check_flag = 0;
}

void Loop_check(void)
{
	loop.cnt_10ms++;
	loop.check_flag = 1;
}

void Duty_Loop(void)
{
	if (!loop.check_flag)
		return;

	loop.check_flag = 0;

	/* 每 10ms 执行一次循迹 */
	if (loop.cnt_10ms >= 10)
	{
		loop.cnt_10ms = 0;
		Track_Control_Update();
	}
}
