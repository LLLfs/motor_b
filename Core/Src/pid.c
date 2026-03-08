#include "pid.h"
#include "tim.h"
#include <stdint.h>
#include "motor.h"
#include "main.h"


void pid_init(pid_t *pid, uint32_t mode, float p, float i, float d)
{
	pid->pid_mode = mode;
	pid->p = p;
	pid->i = i;
	pid->d = d;
}

void motor_target_set(int spe1, int spe2)
{
	if(spe1 >= 0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);
		motorA.target = spe1;
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
		motorA.target = -spe1;
	}

	if(spe2 >= 0)
	{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_RESET);
		motorB.target = spe2;
	}
	else
	{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_SET);
		motorB.target = -spe2;
	}
}

void pid_control(){
	//角度环
	angle.target=-20;
	pid_cal(&angle);
	motor_target_set(-angle.out,angle.out);

	//速度环
	//获取当前速度
	float a=(float)__HAL_TIM_GET_COUNTER(&htim1);
	float b=(float)__HAL_TIM_GET_COUNTER(&htim3);
	if(a>36767){
		a=65535-a;
	}
	if(b>36767){
		b=65535-b;
	}
	motorA.now=a;
	motorB.now=b;
	__HAL_TIM_SET_COUNTER(&htim1,0);
	__HAL_TIM_SET_COUNTER(&htim3,0);

	pid_cal(&motorA);
	pid_cal(&motorB);

	//电机输出限幅度
	pidout_limit(&motorA);
	pidout_limit(&motorB);

	//输入PID控制器计算
	motor_dutyA(motorA.out);
	motor_dutyB(motorB.out);
}

void pid_cal(pid_t *pid)
{
	// 计算当前偏差
	pid->error[0] = pid->target - pid->now;

	// 计算输出
	if(pid->pid_mode == DELTA_PID)  // 增量式
	{
		pid->pout = pid->p * (pid->error[0] - pid->error[1]);
		pid->iout = pid->i * pid->error[0];
		pid->dout = pid->d * (pid->error[0] - 2 * pid->error[1] + pid->error[2]);
		pid->out += pid->pout + pid->iout + pid->dout;
	}
	else if(pid->pid_mode == POSITION_PID)  // 位置式
	{
		pid->pout = pid->p * pid->error[0];
		pid->iout += pid->i * pid->error[0];
		pid->dout = pid->d * (pid->error[0] - pid->error[1]);
		pid->out = pid->pout + pid->iout + pid->dout;
	}

	// 记录前两次偏差
	pid->error[2] = pid->error[1];
	pid->error[1] = pid->error[0];

}

void pidout_limit(pid_t *pid)
{
	// 输出限幅
	if(pid->out>=MAX_DUTY)
		pid->out=MAX_DUTY;
	if(pid->out<=0)
		pid->out=0;
}
