#include "lcd.h"
#include "lcd_init.h"
#include "chart.h"
#include "adc.h"
#include "analyse.h"


uint8_t ScreenBottomBuffer[FRAME_WIDTH][FRAME_HEIGHT/8];	// 底层缓冲区
uint8_t ScreenTopBuffer[FRAME_WIDTH][FRAME_HEIGHT/8];		// 顶层缓冲区
uint8_t IMMEDIATE_REFRESH = 0;
uint8_t REFRESHING_CHART = 0;

float Y_Offset = 0;		// 向上偏移像素数量
float X_Offset = 0;		// 向右偏移像素数量
float Scale = 1;			// 图像放大倍数
uint8_t ScaleIndex = 2;
float ScaleList[6] = {0.1, 0.5, 1, 2, 5, 10};

void SetX_Offset(float value)
{
	X_Offset = value;
}

float GetX_Offset(void)
{
	return X_Offset;
}

void SetY_Offset(float value)
{
	Y_Offset = value;
}

float GetY_Offset(void)
{
	return Y_Offset;
}

float GetScale(void)
{
	return Scale;
}

uint8_t GetScaleIndex(void)
{
	return ScaleIndex;
}

void SetScaleIndex(uint8_t value)
{
	if (value>5) return;
	ScaleIndex = value;
	Scale = ScaleList[value];
}
// 数据先写入顶层缓冲区，刷新时再写入底层缓冲区并且写入屏幕

/*
WritePixel: 向顶层缓冲区写入像素
	@param x: chart内部的x坐标
	@param y: chart内部的y坐标
	@param value: 颜色。只有1或0 (value = white 1 /black 0)
*/
void WritePixel(uint8_t x, uint8_t y, uint8_t value)
{
	if (x >= FRAME_WIDTH || y >= FRAME_HEIGHT)	return;
	uint8_t x_index = x;
	uint8_t y_index = y / 8;
	uint8_t bit = y % 8;		// 操作的位的位置
	uint8_t data = ScreenTopBuffer[x_index][y_index];
	
	if (value==1)
	{
		data = data | (0x80 >> bit);
	}
	else
	{
		data = data & (~(0x80 >> bit));
	}
	ScreenTopBuffer[x_index][y_index] = data;
}

/*
WritePixelRefresh: 向顶层缓冲区写入像素,并且立即刷新这一点
	@param x: chart内部的x坐标
	@param y: chart内部的y坐标
	@param value: 颜色。只有1或0 (value = white 1 /black 0)
*/
void WritePixelRefresh(uint8_t x, uint8_t y, uint8_t value)
{
	if (x >= FRAME_WIDTH || y >= FRAME_HEIGHT)	return;
	uint8_t x_index = x;
	uint8_t y_index = y / 8;
	uint8_t bit = y % 8;		// 操作的位的位置
	uint8_t data = ScreenTopBuffer[x_index][y_index];
	
	if (value==1)
	{
		data = data | (0x80 >> bit);
	}
	else
	{
		data = data & (~(0x80 >> bit));
	}
	ScreenTopBuffer[x_index][y_index] = data;
	ScreenBottomBuffer[x_index][y_index] = data;
	
	LCD_DrawPoint(x, y, value == 0 ? BLACK : WHITE);
}

void RefreshChart(void)
{
	uint8_t top_data = 0, bottom_data = 0;
	REFRESHING_CHART = 1;
	for (uint8_t x=0; x<FRAME_WIDTH; x++)
	{
		for (uint8_t y=0; y<FRAME_HEIGHT/8; y++)
		{
			top_data = ScreenTopBuffer[x][y];
			bottom_data = ScreenBottomBuffer[x][y];
			if (bottom_data != top_data)
			{
				//LCD_Address_Set(FRAME_START_X+x, FRAME_START_Y+y*8, FRAME_START_X+x, FRAME_START_Y+y*8+7);
				ScreenBottomBuffer[x][y] = top_data;
				for(uint8_t t=0;t<8;t++)
				{
					if(top_data&(0x80>>t))LCD_DrawPoint(FRAME_START_X+x, FRAME_START_Y+y*8+t, WHITE);
					else LCD_DrawPoint(FRAME_START_X+x, FRAME_START_Y+y*8+t, BLACK);

				}
			}
		}
	}
	REFRESHING_CHART = 0;
}

void Buffer_DrawLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2,uint8_t value)
{
	uint8_t t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance;
	int incx,incy,uRow,uCol;
	delta_x=x2-x1; //计算坐标增量 
	delta_y=y2-y1;
	uRow=x1;//画线起点坐标
	uCol=y1;
	if(delta_x>0)incx=1; //设置单步方向 
	else if (delta_x==0)incx=0;//垂直线 
	else {incx=-1;delta_x=-delta_x;}
	if(delta_y>0)incy=1;
	else if (delta_y==0)incy=0;//水平线 
	else {incy=-1;delta_y=-delta_y;}
	if(delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
	else distance=delta_y;
	for(t=0;t<distance+1;t++)
	{
		WritePixel(uRow, uCol, value);
		xerr+=delta_x;
		yerr+=delta_y;
		if(xerr>distance)
		{
			xerr-=distance;
			uRow+=incx;
		}
		if(yerr>distance)
		{
			yerr-=distance;
			uCol+=incy;
		}
	}
}
void ChartInit(void)
{
	for (uint8_t x=0; x<FRAME_WIDTH; x++)
	{
		for (uint8_t y=0; y<FRAME_HEIGHT/8; y++)
		{
			ScreenBottomBuffer[x][y] = 0;
			ScreenTopBuffer[x][y] = 0;
		}
	}
	DrawFrame();
	RefreshChart();
}

/*
DrawFrame: 绘制chart的框架
*/
void DrawFrame(void)
{
	int i,j;
	
	Buffer_DrawLine(0, FRAME_DIV_HEIGHT*FRAME_Y_DIV,
				 FRAME_WIDTH, FRAME_DIV_HEIGHT*FRAME_Y_DIV,
				 1);
	
    Buffer_DrawLine(0, 0, 0, FRAME_HEIGHT, 1);
        
    for (j=0; j<FRAME_Y_DIV*2; j++)
    {
        for (i=0; i<FRAME_WIDTH-3; i+=6)
        {
            Buffer_DrawLine(i, FRAME_DIV_HEIGHT*j, i+3, FRAME_DIV_HEIGHT*j, 1);
        }
    }
    
	for (i=0; i<FRAME_WIDTH-3; i+=6)
		{
			Buffer_DrawLine(i, FRAME_DIV_HEIGHT*(FRAME_Y_DIV*2)-1, i+3, FRAME_DIV_HEIGHT*(FRAME_Y_DIV*2)-1, 1);
		}
		
    for (i=1; i<=FRAME_X_DIV; i++)
    {
        for (j=0; j<FRAME_HEIGHT-3; j+=6)
        {
            Buffer_DrawLine(i*FRAME_DIV_WIDTH, j, i*FRAME_DIV_WIDTH, j+3, 1);
        }
    }

	for (j=0; j<FRAME_HEIGHT-3; j+=6)
	{
		Buffer_DrawLine(FRAME_X_DIV*FRAME_DIV_WIDTH-1, j, FRAME_X_DIV*FRAME_DIV_WIDTH-1, j+3, 1);
	}
    
}


void DrawWave(void)
{
	int16_t* SampleResult = GetSampleResult();
	for (uint8_t x=0; x<FRAME_WIDTH; x++)
	{
		for (uint8_t y=0; y<FRAME_HEIGHT/8; y++)
		{
			ScreenTopBuffer[x][y] = 0;
		}
	}
	DrawFrame();
	for (int16_t x=0; x<FRAME_WIDTH; x++)
	{
		if (x+X_Offset<FRAME_WIDTH && x+X_Offset>=0)
		{
			int16_t data = *(SampleResult+x);
			//int16_t y = FRAME_HEIGHT/2 - (data - 2048) * FRAME_HEIGHT / 4096;
//			int16_t delta_y = (data - (4096*(-VOLTAGE_WHEN_ADC_ZERO/3.3))) * FRAME_HEIGHT / (4096.0 - 4096*(-VOLTAGE_WHEN_ADC_ZERO/3.3));
			int16_t delta_y = (int16_t)((data - 3115) * FRAME_HEIGHT / 2 / 980);
			int16_t y = (int16_t)FRAME_HEIGHT/2 - delta_y*Scale - Y_Offset;
			if (y >= 0 && y < FRAME_HEIGHT)
			{
				WritePixel(x, y, 1);
			}
			// WritePixel(x, FRAME_HEIGHT-FRAME_HEIGHT * data / 4096 - 1, 1);
			// if (FRAME_HEIGHT/2+(y-(FRAME_HEIGHT/2))*Scale+Y_Offset)
		}

	}
	
}

uint8_t GetRefreshingChart(void)
{
	return REFRESHING_CHART;
}


uint8_t FormerCursor = 0;
uint8_t CurrentCursor = 0;

void DeleteCursor(void)
{
	LCD_DrawLine(FRAME_START_X + CurrentCursor, FRAME_START_Y, FRAME_START_X + CurrentCursor, FRAME_START_Y + FRAME_HEIGHT, BLACK);
	for (uint8_t y=0; y<FRAME_HEIGHT/8; y++)
	{
		ScreenBottomBuffer[CurrentCursor][y] = 0x00;
//		if (CurrentCursor > 0)	ScreenBottomBuffer[CurrentCursor-1][y] = 0x00;
//		if (CurrentCursor < FRAME_WIDTH-1)	ScreenBottomBuffer[CurrentCursor+1][y] = 0x00;
	}
	RefreshChart();
}
void SetCursor(uint8_t value)
{
	if (value >= 250)	value = SAMPLE_POINTS_COUNT-1;
	else if (value >= SAMPLE_POINTS_COUNT)	value = 0;
	// 先去除原来的Cursor
	DeleteCursor();
	
	// 绘制Cursor
	FormerCursor = CurrentCursor;
	CurrentCursor = value;
	
	LCD_DrawLine(FRAME_START_X + value, FRAME_START_Y, FRAME_START_X + value, FRAME_START_Y + FRAME_HEIGHT, RED);
//	if (CurrentCursor > 0)	LCD_DrawLine(FRAME_START_X + value - 1, FRAME_START_Y, FRAME_START_X + value - 1, FRAME_START_Y + FRAME_HEIGHT, RED);
//	if (CurrentCursor < FRAME_WIDTH-1)	LCD_DrawLine(FRAME_START_X + value + 1, FRAME_START_Y, FRAME_START_X + value + 1, FRAME_START_Y + FRAME_HEIGHT, RED);

//	Buffer_DrawLine(FRAME_START_X + value, FRAME_START_Y, FRAME_START_X + value, FRAME_START_Y + FRAME_HEIGHT, 1);
//	if (CurrentCursor > 0)	Buffer_DrawLine(FRAME_START_X + value - 1, FRAME_START_Y, FRAME_START_X + value - 1, FRAME_START_Y + FRAME_HEIGHT, 1);
//	if (CurrentCursor < FRAME_WIDTH-1)	Buffer_DrawLine(FRAME_START_X + value + 1, FRAME_START_Y, FRAME_START_X + value + 1, FRAME_START_Y + FRAME_HEIGHT, 1);
}

uint8_t GetCursor(void)
{
	return CurrentCursor;
}
