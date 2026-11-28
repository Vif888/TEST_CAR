#include "control.h"
#include "bsp_track.h"
#include "bsp_motor.h"
#include "bsp_led.h"

static u8 last_bias = 0;
static u16 led_hb = 0;

void Track_Control_Init(void)
{
	last_bias = 0;
	led_hb = 0;
	Motor_Stop();
}

static void Track_ApplySpeed(s16 left_speed, s16 right_speed)
{
#if MOTOR_LEFT_REVERSE
	left_speed = -left_speed;
#endif
#if MOTOR_RIGHT_REVERSE
	right_speed = -right_speed;
#endif
	Motor_SetSpeed(left_speed, right_speed);
}

void Track_Control_Update(void)
{
	TrackSensor_t s;
	s16 left_speed;
	s16 right_speed;
	u8 any_line;

	Track_Read(&s);
	any_line = (s.left || s.mid || s.right);

	/*
	 * LED 显示规则：
	 * - 任一传感器判为黑线：常亮
	 * - 都没压线：约 1 秒闪一次（证明主循环在跑）
	 */
	if (any_line)
	{
		Led_On();
	}
	else
	{
		led_hb++;
		if (led_hb >= 50) /* 10ms * 50 = 500ms 翻转 */
		{
			led_hb = 0;
			Led_Toggle();
		}
	}

	if (s.left && !s.mid && !s.right)
	{
		last_bias = 1;
		left_speed = -TRACK_SHARP_SPEED;
		right_speed = TRACK_SHARP_SPEED;
	}
	else if (s.left && s.mid && !s.right)
	{
		last_bias = 1;
		left_speed = TRACK_TURN_SPEED / 3;
		right_speed = TRACK_BASE_SPEED;
	}
	else if (!s.left && !s.mid && s.right)
	{
		last_bias = 2;
		left_speed = TRACK_SHARP_SPEED;
		right_speed = -TRACK_SHARP_SPEED;
	}
	else if (!s.left && s.mid && s.right)
	{
		last_bias = 2;
		left_speed = TRACK_BASE_SPEED;
		right_speed = TRACK_TURN_SPEED / 3;
	}
	else if ((!s.left && s.mid && !s.right) || (s.left && s.mid && s.right))
	{
		if (s.mid)
			last_bias = 0;
		left_speed = TRACK_BASE_SPEED;
		right_speed = TRACK_BASE_SPEED;
	}
	else if (s.left && !s.mid && s.right)
	{
		left_speed = TRACK_TURN_SPEED;
		right_speed = TRACK_TURN_SPEED;
	}
	else
	{
		if (last_bias == 1)
		{
			left_speed = -TRACK_SEARCH_SPEED;
			right_speed = TRACK_SEARCH_SPEED;
		}
		else
		{
			left_speed = TRACK_SEARCH_SPEED;
			right_speed = -TRACK_SEARCH_SPEED;
		}
	}

	Track_ApplySpeed(left_speed, right_speed);
}
