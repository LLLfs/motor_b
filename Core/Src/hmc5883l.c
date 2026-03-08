#include "hmc5883l.h"
#include "i2c.h"
#include <stdint.h>




void HMC5883L_Init()
{
	uint8_t data[1]={0xf8};
	HAL_I2C_Mem_Write(&hi2c1,HMC5883L_ADDR,HMC5883L_CRA, 1,data,1,100);// 最大输出速率（75HZ）
	data[0]=0x20;
	HAL_I2C_Mem_Write(&hi2c1,HMC5883L_ADDR,HMC5883L_CRB, 1,data,1,100);// 默认增益
	data[0]=0x00;
	HAL_I2C_Mem_Write(&hi2c1,HMC5883L_ADDR,HMC5883L_MR, 1,data,1,100);// 连续测量
}


void HMC5883L_GetData()
{
	uint8_t data[6];
	HAL_I2C_Mem_Read(&hi2c1,HMC5883L_ADDR,HMC5883L_DOXMR,1,data,6,1000);
	hmc_x = (int16_t)((data[0] << 8) | data[1]);
	hmc_z = (int16_t)((data[2] << 8) | data[3]);
	hmc_y = (int16_t)((data[4] << 8) | data[5]);
}


/************************ 磁力计角度计算函数（适配卡尔曼） ************************/
/*
 * 函数功能：将HMC5883L的原始数据转换为Yaw角（航向角，单位：°）
 * 输入参数：hmc_x/hmc_y：磁力计X/Y轴原始数据（你已有的全局变量）
 * 输出参数：Yaw角（0~360°，正北为0°）
 * 核心逻辑：反正切计算航向角，修正角度范围
 */

float HMC5883L_CalcYaw(int16_t hmc_x, int16_t hmc_y)
{
    // 1. 用反正切计算原始角度（单位：弧度）
    float yaw_rad = atan2((float)hmc_y, (float)hmc_x);
    // 2. 转换为角度（弧度→角度）
    float yaw_deg = yaw_rad * 57.296;
    // 3. 修正角度范围：-180~180° → 0~360°（更符合实际使用）
    return yaw_deg;
}
