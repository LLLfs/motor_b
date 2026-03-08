#ifndef __hmc5883l_H_
#include <stdint.h>
#include <math.h>
#define HMC5883L_ADDR 0x3c
#define HMC5883L_CRA 0x00
#define HMC5883L_CRB 0x01
#define HMC5883L_MR 0x02
#define HMC5883L_DOXMR 0x03
#define HMC5883L_DOXLR 0x04
#define HMC5883L_DOZMR 0x05
#define HMC5883L_DOZLR 0x06
#define HMC5883L_DOYMR 0x07
#define HMC5883L_DOYLR 0x08
#define HMC5883L_SR 0x09
#define HMC5883L_IRA 0x0A
#define HMC5883L_IRB 0x0B
#define HMC5883L_IRC 0x0C

void HMC5883L_Init(void);
void HMC5883L_GetData(void);
float HMC5883L_CalcYaw(int16_t hmc_x, int16_t hmc_y);
extern int16_t hmc_x, hmc_y, hmc_z;
#endif
