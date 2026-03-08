#ifndef SERIAL_H
#define SERIAL_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

// 声明外部变量（供serial.c使用，这些变量定义在main.c中）
// 如果变量在serial.c中定义，可将下面的extern去掉，移到serial.c中
extern uint8_t uart_rx_buf[];          // 串口接收缓冲区
extern uint16_t uart_rx_index;         // 缓冲区索引
extern uint8_t uart_rx_complete_flag;  // 帧接收完成标志

/**
 * @brief  串口数据包解析函数
 * @note   解析格式：K[P/I/D/T]数值M（如KP8.0M、KI0.5M、KT15.0M）
 * @retval 0-解析成功，1-格式错误，2-参数类型错误
 */
uint8_t uart_parse_packet(void);

/**
 * @brief  串口接收初始化函数
 * @note   开启USART1的中断接收（每次接收1个字节）
 * @retval None
 */
void uart_rx_init(void);

/**
 * @brief  串口数据处理函数
 * @note   检测到完整帧后，调用解析函数处理
 * @retval None
 */
void uart_data_process(void);

/**
 * @brief  串口格式化打印函数（类似printf）
 * @note   适配STM32 HAL库，支持可变参数
 * @param  huart: 串口句柄（如&huart1）
 * @param  format: 格式化字符串
 * @param  ...: 可变参数
 * @retval None
 */
void UART_printf(UART_HandleTypeDef *huart, const char *format, ...);

#endif /* SERIAL_H */
