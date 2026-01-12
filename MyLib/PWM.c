#include "PWM.h"

void PWM_set_duty(TIM_HandleTypeDef *tim, uint32_t chanel, uint8_t duty)
{
	uint16_t crr = (uint16_t)duty*((tim->Instance->ARR) + 1)/100 - 1;
	switch(chanel)
	{
		case TIM_CHANNEL_1:
			tim->Instance->CCR1 = crr;
			break;
		case TIM_CHANNEL_2:
			tim->Instance->CCR2 = crr;
			break;
		case TIM_CHANNEL_3:
			tim->Instance->CCR3 = crr;
			break;
		case TIM_CHANNEL_4:
			tim->Instance->CCR4 = crr;
			break;
	}
}
