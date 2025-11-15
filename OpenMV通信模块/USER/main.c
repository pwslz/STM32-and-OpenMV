#include "stm32f10x.h"
#include "sys.h"
#include "delay.h"
#include "oled.h"
#include "uart.h"
#include "stdio.h"
#include "string.h"

// 全局变量
char rx_buffer[64] = {0};
u8 rx_index = 0;
u8 data_ready = 0;

// 函数声明
void DisplayStartup(void);
void DisplayRawData(char* data);

// 检查是否有新数据
u8 IsResultUpdated(void)
{
    if(data_ready)
    {
        data_ready = 0; // 清除标志
        return 1;
    }
    return 0;
}

// 显示启动界面
void DisplayStartup(void)
{
    OLED_Clear();
    OLED_ShowString(15, 0, "STM32F103C8T6", 16, 1);
	OLED_ShowChinese(16,30,0,16,1);//口
	OLED_ShowChinese(32,30,1,16,1);//罩
	OLED_ShowChinese(48,30,2,16,1);//检
	OLED_ShowChinese(64,30,3,16,1);//测
	OLED_ShowChinese(80,30,4,16,1);//系
	OLED_ShowChinese(96,30,5,16,1);//统
    OLED_Refresh();
    delay_ms(2000);
}


void DisplayRawData(char* data)
{
    char display_str[32];
	char label_str[32];
    char confidence_str[32];
	char* comma_pos;
    
    OLED_Clear();
    
    // 显示标题
	OLED_ShowChinese(32,0,0,16,1);//口
	OLED_ShowChinese(48,0,1,16,1);//罩
	OLED_ShowChinese(64,0,2,16,1);//检
	OLED_ShowChinese(80,0,3,16,1);//测
    
    // 将接收到的数据格式化为"标签,置信度%"的格式
    sprintf(display_str, "%s%%", data);
	
	comma_pos = strchr(data, ',');
    
    if(comma_pos != NULL)
    {
        // 分离标签和置信度
        int label_len = comma_pos - data;
        strncpy(label_str, data, label_len);
        label_str[label_len] = '\0';
        strcpy(confidence_str, comma_pos + 1);
        
        // 将标签中文化
        if(strcmp(label_str, "face") == 0)
        {
            // 显示"未戴口罩"
            OLED_ShowChinese(10,25,10,16,1); // 未
            OLED_ShowChinese(26,25,12,16,1); // 戴
			OLED_ShowChinese(42,25,0,16,1);//口
			OLED_ShowChinese(58,25,1,16,1);//罩
        }
        else if(strcmp(label_str, "mask") == 0)
        {
            // 显示"已戴口罩"
            OLED_ShowChinese(10,25,11,16,1); // 已
            OLED_ShowChinese(26,25,12,16,1); // 戴
			OLED_ShowChinese(42,25,0,16,1);//口
			OLED_ShowChinese(58,25,1,16,1);//罩
        }
        else
        {
            // 未知标签，显示原始标签
            OLED_ShowChinese(10,25,13,16,1); // 不
            OLED_ShowChinese(26,25,14,16,1); // 确
			OLED_ShowChinese(42,25,15,16,1);//定
			OLED_ShowChinese(58,25,16,16,1);//情
			OLED_ShowChinese(74,25,17,16,1);//况
        }
        
        // 显示置信度百分比
        sprintf(display_str, "%s%%", confidence_str);
        OLED_ShowString(80, 40, (u8*)display_str, 16, 1);
    }
	else
	{
			// 数据格式错误，显示原始数据
			sprintf(display_str, "%s", data);
			OLED_ShowString(10, 25, (u8*)display_str, 16, 1);
	}
    
    OLED_Refresh();
    
    printf("Display: %s\r\n", display_str);
}



int main(void)
{
    char last_displayed_data[64] = "init";
    u32 last_result_time = 0;
    
    delay_init();
    OLED_Init();
    USART1_Init(); // 使用默认波特率
    
    // 显示启动界面
    DisplayStartup();
    
    printf("Mask Detection System Started\r\n");
    
    while(1)
    {
        // 检查是否有新的UART数据
        if(IsResultUpdated())
        {
            // 只有在数据改变时才刷新显示
            if(strcmp(rx_buffer, last_displayed_data) != 0)
            {
                DisplayRawData(rx_buffer);
                strcpy(last_displayed_data, rx_buffer);
            }
            
            last_result_time = 0;
        }
        
        delay_ms(1);
    }
}
