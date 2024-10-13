#include "stm32f10x.h"                  // Device header
#include "lcd_init.h"
#include "lcd.h"
#include "chart.h"
#include "adc.h"
#include "pbdata.h"
#include "Serial.h"
#include "UI.h"
#include "adc.h"

/*
屏幕下方设置区刷新思路：
为了防止设置区刷新与波形区刷新冲突，串口接收到事件时现将事件存入队列。
检测当前波形区是否正在刷新。若是，则无动作。若否，则刷新下方设置区。
考虑到由于更改了设置，可以直接舍弃已经采样的ADC值，打断正在进行的ADC。
在主循环内也会刷新下方设置区。
*/
int main(void)
{
	Serial_Init();
	AD_Init();
	LCD_Init();
	LCD_Fill(0, 0, 240, 240, BLACK);
	
	LCD_DrawLine(0, 160, 240, 160, WHITE);
	LCD_DrawLine(0, 180, 240, 180, WHITE);
	
	ChartInit();
	DrawFrame();
	
	UI_init();
	
	// LCD_ShowFloatNum(120, 200, DivideFloat(10000.0, 30.0), 7, WHITE, BLACK, 16);
	while (1)
	{
		ADC_Sample();
		DrawWave();
		RefreshChart();
		ExecuteUIEvents();
		RefreshUI();
		//adc_value = ADC_GetValue();
		//LCD_ShowIntNum(24, 160, adc_count++, 6, BLACK, WHITE, 16);
		//LCD_ShowIntNum(24, 180, adc_value, 6, BLACK, WHITE, 16);
//		delay_ms(200);
	}
}
