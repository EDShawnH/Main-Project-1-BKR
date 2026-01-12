#include "Motor.h"
#include "PWM.h"

void Motor_control(Motor_Typedef *motor, MotorState state, uint8_t speed)
{
	switch(state)
	{
		case MOTOR_STOP:
			HAL_GPIO_WritePin(motor -> GPIOx, motor -> GPIO_Pin, GPIO_PIN_RESET);
			PWM_set_duty(motor -> tim, motor -> chanel, 0);
			break;
		case MOTOR_CW:
			HAL_GPIO_WritePin(motor -> GPIOx, motor -> GPIO_Pin, GPIO_PIN_RESET);
			PWM_set_duty(motor -> tim, motor -> chanel, speed);
			break;
		case MOTOR_CCW:
			HAL_GPIO_WritePin(motor -> GPIOx, motor -> GPIO_Pin, GPIO_PIN_SET);
			PWM_set_duty(motor -> tim, motor -> chanel, 100 - (speed));
			break;
		default:
			break;
	}
}

void Motor_init(Motor_Typedef *motor, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, 
								TIM_HandleTypeDef *tim, uint32_t chanel)
{
	motor -> GPIOx = GPIOx;
	motor -> GPIO_Pin = GPIO_Pin;
	motor -> tim = tim;
	motor -> chanel = chanel;
	
	HAL_TIM_PWM_Start(motor -> tim, motor -> chanel);
}
