#include "Car.h"
#include "Motor.h"

Motor_Typedef motorL;	
Motor_Typedef motorR;

void Car_Turn_Left(uint8_t speed)
{
	Motor_control(&motorL, MOTOR_CCW, speed);
	Motor_control(&motorR, MOTOR_CW, speed);
}

void Car_Turn_Right(uint8_t speed)
{
	Motor_control(&motorL, MOTOR_CW, speed);
	Motor_control(&motorR, MOTOR_CCW, speed);
}

void Car_Move_Forward(uint8_t speedL, uint8_t speedR)
{
	Motor_control(&motorL, MOTOR_CW, speedL);
	Motor_control(&motorR, MOTOR_CW, speedR);
}

void Car_Move_Backward(uint8_t speedL, uint8_t speedR)
{
	Motor_control(&motorL, MOTOR_CCW, speedL);
	Motor_control(&motorR, MOTOR_CCW, speedR);
}

void Car_Stop(void)
{
	Motor_control(&motorL, MOTOR_STOP, 0);
	Motor_control(&motorR, MOTOR_STOP, 0);
}

void Car_control(Car_Typedef car)
{
	switch(car.state)
	{
		case STOP:
			Car_Stop();
			break;
		case MOVE_FW:
			Car_Move_Forward(car.speed,car.speed);
			break;
		case MOVE_BW:
			Car_Move_Backward(car.speed,car.speed);
			break;
		case TURN_L:
			Car_Turn_Left(car.speed/2);
			break;
		case TURN_R:
			Car_Turn_Right(car.speed/2);
			break;
		case FW_L:
			Car_Move_Forward(car.speed/2,car.speed);
			break;
		case FW_R:
			Car_Move_Forward(car.speed,car.speed/2);
			break;
		case BW_L:
			Car_Move_Backward(car.speed/2,car.speed);
			break;
		case BW_R:
			Car_Move_Backward(car.speed,car.speed/2);
			break;
		default:
			break;
	}
}

void Car_init(Car_Typedef* car, GPIO_TypeDef *io_port_L, uint16_t io_pin_L, TIM_HandleTypeDef *timL, uint32_t chanelL,
	GPIO_TypeDef *io_port_R, uint16_t io_pin_R, TIM_HandleTypeDef *timR, uint32_t chanelR)
{
	car -> state = MOVE_FW;
	car -> speed = 100;
	
	Motor_init(&motorL, io_port_L, io_pin_L, timL, chanelL);
	Motor_init(&motorR, io_port_R, io_pin_R, timR, chanelR);
	
	Car_control(*car);
}
