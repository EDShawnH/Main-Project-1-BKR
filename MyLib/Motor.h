#ifndef MOTOR_H
#define MOTOR_H
#include "stm32f1xx.h" 

typedef enum
{
	MOTOR_STOP,
	MOTOR_CW,
	MOTOR_CCW,
}MotorState;

typedef struct
{
	GPIO_TypeDef *GPIOx;
	uint16_t GPIO_Pin;
	
	TIM_HandleTypeDef *tim;
	uint32_t chanel;
	
	MotorState state;
	uint8_t speed;
	
} Motor_Typedef;

void Motor_control(Motor_Typedef *motor, MotorState state, uint8_t speed);
void Motor_init(Motor_Typedef *motor, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, 
								TIM_HandleTypeDef *tim, uint32_t chanel);

#endif
