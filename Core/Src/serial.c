#include "serial.h"
#include "usart.h"
#include <string.h>
#include <stdlib.h>
#include "pid.h"

// 外部引用main.c中的全局变量
extern uint8_t uart_rx_buf[];
extern uint16_t uart_rx_index;
extern uint8_t uart_rx_complete_flag;

// 直接定义缓冲区大小（和main.c的64保持一致）
#define UART_BUF_LEN 64

uint8_t uart_parse_packet(void)
{
    uint8_t ret = 1;  // 默认格式错误
    uint8_t head_idx = 0xFF, tail_idx = 0xFF;
    char param_type = 0;
    float param_value = 0.0f;

    uart_rx_complete_flag = 0;

    // 查找包头包尾
    for (uint16_t i = 0; i < uart_rx_index; i++)
    {
        if (uart_rx_buf[i] == 'K' && head_idx == 0xFF) head_idx = i;
        if (uart_rx_buf[i] == 'M') tail_idx = i;
    }

    // 校验格式
    if (head_idx != 0xFF && tail_idx != 0xFF && head_idx < tail_idx && (tail_idx - head_idx) > 2)
    {
        param_type = uart_rx_buf[head_idx + 1];
        if (param_type != 'P' && param_type != 'I' && param_type != 'D' && param_type != 'T')
        {
            ret = 2;
            goto parse_exit;
        }

        // 提取数字
        char num_str[32] = {0};
        uint16_t num_len = tail_idx - (head_idx + 2);
        if (num_len > 0 && num_len < 32)
        {
            memcpy(num_str, &uart_rx_buf[head_idx + 2], num_len);
            param_value = atof(num_str);

            // 参数范围限制
            if (param_value < 0.0f) param_value = 0.0f;
            if (param_value > 20.0f) param_value = 20.0f;

            // 更新参数
            switch (param_type)
            {
                case 'P': motorA.p = param_value; break;
                case 'I': motorA.i = param_value; break;
                case 'D': motorA.d = param_value; break;
                case 'T': motorA.target = param_value; break;
                default: break;
            }

            // 回显
            char echo_buf[64] = {0};
            snprintf(echo_buf, sizeof(echo_buf), "修改成功：%c=%.2f\r\n", param_type, param_value);
            HAL_UART_Transmit(&huart1, (uint8_t *)echo_buf, strlen(echo_buf), 100);
            ret = 0;
        }
    }

parse_exit:
    // ========== 核心修复：删除sizeof，改用固定值UART_BUF_LEN ==========
    uart_rx_index = 0;
    memset(uart_rx_buf, 0, UART_BUF_LEN);  // 用64替换sizeof(uart_rx_buf)

    // 失败回显
    if (ret == 1) {
        HAL_UART_Transmit(&huart1, (uint8_t *)"格式错误\r\n", 9, 100);
    } else if (ret == 2) {
        HAL_UART_Transmit(&huart1, (uint8_t *)"参数类型错误\r\n", 12, 100);
    }

    return ret;
}

void uart_rx_init(void)
{
    HAL_UART_Receive_IT(&huart1, (uint8_t *)&USART1->DR, 1);
}

void uart_data_process(void)
{
    if (uart_rx_complete_flag)
    {
        uart_parse_packet();
    }
}

