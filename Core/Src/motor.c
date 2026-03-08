#include "motor.h"
#include <stdint.h>
#include "tim.h"
#define IN1_TIM &htim2
#define IN2_TIM &htim2
#define IN1_CH TIM_CHANNEL_1
#define IN2_CH TIM_CHANNEL_2
int MAX_DUTY=1000;

void motor_init(){

	HAL_TIM_PWM_Start(IN1_TIM,IN1_CH);
	HAL_TIM_PWM_Start(IN2_TIM,IN2_CH);


}


void motor_dutyA(uint16_t duty){

	__HAL_TIM_SET_COMPARE(IN1_TIM,IN1_CH,duty);

	if(duty>1000)duty=1000;

	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_RESET);


}


void motor_dutyB(uint16_t duty){

	__HAL_TIM_SET_COMPARE(IN2_TIM,IN2_CH,duty);


	if(duty>1000)duty=1000;

	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_RESET);


}


