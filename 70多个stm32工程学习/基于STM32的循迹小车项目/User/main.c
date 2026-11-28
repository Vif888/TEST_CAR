#include "stm32f10x.h"
#include "init.h"
#include "scheduler.h"

int main(void)
{
	All_Init();

	while (1)
	{
		Duty_Loop();
	}
}
