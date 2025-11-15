#include "uart.h"
#include "stm32f10x.h"
#include <string.h>

// 全局变量定义
extern char rx_buffer[64];
extern u8 rx_index;
extern u8 data_ready;

void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
    
    // USART1 TX - PA9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // USART1 RX - PA10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 固定波特率为115200，与OpenMV匹配
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    
    USART_Init(USART1, &USART_InitStructure);
    
    // 使能USART1接收中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    
    // 设置USART1中断优先级
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    USART_Cmd(USART1, ENABLE);
}

// UART1中断服务函数 - 接收OpenMV数据
void USART1_IRQHandler(void)
{
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        char received_char = USART_ReceiveData(USART1);
        
        // 如果收到换行符，表示一条完整数据接收完成
        if(received_char == '\n')
        {
            rx_buffer[rx_index] = '\0'; // 字符串结束符
            data_ready = 1;             // 设置数据就绪标志
            rx_index = 0;               // 重置索引
        }
        else
        {
            // 将字符存入缓冲区
            if(rx_index < sizeof(rx_buffer) - 1)
            {
                rx_buffer[rx_index++] = received_char;
            }
        }
    }
}

void USART1_SendByte(u8 byte)
{
    USART_SendData(USART1, byte);
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void USART1_SendString(char *str)
{
    while(*str)
    {
        USART1_SendByte(*str++);
    }
}

// 简化的字符串处理中断函数
//void USART1_IRQHandler(void)          
//{
//    static char data_buffer[32] = {0};  // 字符串缓冲区
//    static u8 data_index = 0;
//    u8 received_data;
//    char *comma_pos;  // 将变量声明移到函数开头
//    
//    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
//    {
//        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
//        received_data = USART_ReceiveData(USART1);
//        
//        // 如果收到换行符，处理完整字符串
//        if(received_data == '\n' || received_data == '\r')
//        {
//            if(data_index > 0)
//            {
//                data_buffer[data_index] = '\0';  // 字符串结束符
//                
//                // 解析字符串：格式为 "标签,置信度"
//                comma_pos = strchr(data_buffer, ',');  // 现在只是赋值
//                if(comma_pos != NULL)
//                {
//                    *comma_pos = '\0';  // 分割字符串
//                    
//                    // 复制标签
//                    strncpy(mask_label, data_buffer, sizeof(mask_label)-1);
//                    mask_label[sizeof(mask_label)-1] = '\0';
//                    
//                    // 转换置信度
//                    mask_confidence = atoi(comma_pos + 1);
//                    
//                    result_updated = 1;
//                }
//            }
//            data_index = 0;  // 重置索引
//        }
//        else if(data_index < sizeof(data_buffer) - 1)  // 防止缓冲区溢出
//        {
//            data_buffer[data_index++] = received_data;
//        }
//        else
//        {
//            // 缓冲区满，重置
//            data_index = 0;
//        }
//    }
//}
