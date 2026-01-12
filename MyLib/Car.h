#ifndef CAR_H
#define CAR_H
#include "stm32f1xx.h" 
#include "Motor.h"

typedef enum
{
	STOP,
	
	MOVE_FW,
	MOVE_BW,
	
	TURN_L,
	TURN_R,
	
	FW_L,
	FW_R,
	
	BW_L,
	BW_R,
	
} CarState;

typedef struct
{
	CarState state;
	uint8_t speed;
	
} Car_Typedef;

void Car_Turn_Left(uint8_t speed);
void Car_Turn_Right(uint8_t speed);
void Car_Move_Forward(uint8_t speedL, uint8_t speedR);
void Car_Move_Backward(uint8_t speedL, uint8_t speedR);
void Car_Stop(void);
void Car_control(Car_Typedef car);
void Car_init(Car_Typedef* car, GPIO_TypeDef *io_port_L, uint16_t io_pin_L, TIM_HandleTypeDef *timL, uint32_t chanelL,
	GPIO_TypeDef *io_port_R, uint16_t io_pin_R, TIM_HandleTypeDef *timR, uint32_t chanelR);

#endif
