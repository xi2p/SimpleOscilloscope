#ifndef __CHART_H__
#define __CHART_H__

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 240

#define FRAME_START_X 24	// 波形显示区域的左上起始x坐标
#define FRAME_START_Y 12	// 波形显示区域的左上起始y坐标
#define FRAME_WIDTH 192		// 波形显示区域的宽度px
#define FRAME_HEIGHT 128	// 波形显示区域的高度px
#define FRAME_X_DIV 6		// 波形显示区域的x轴的格数
#define FRAME_Y_DIV 2		// 波形显示区域的y轴的格数(0上)
#define FRAME_DIV_WIDTH (FRAME_WIDTH/FRAME_X_DIV)			// 波形显示区域的每格的宽度px
#define FRAME_DIV_HEIGHT (FRAME_HEIGHT/FRAME_Y_DIV/2)		// 波形显示区域的每格的高度px

void SetX_Offset(float value);
float GetX_Offset(void);
void SetY_Offset(float value);
float GetY_Offset(void);
float GetScale(void);
uint8_t GetScaleIndex(void);

void SetScaleIndex(uint8_t value);
void WritePixel(uint8_t x, uint8_t y, uint8_t value);
void RefreshChart(void);
void Buffer_DrawLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2,uint8_t value);
void ChartInit(void);
void DrawFrame(void);
void DrawWave(void);
uint8_t GetRefreshingChart(void);
void DeleteCursor(void);
void SetCursor(uint8_t value);
uint8_t GetCursor(void);
#endif
