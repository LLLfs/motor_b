#ifndef __motor_H_
#define __motor_H_
#include <stdint.h>

void motor_init(void);
void motor_dutyA(uint16_t duty);
void motor_dutyB(uint16_t duty);

#endif
