#include "lcd.h"
#include "adc.h"
#include "UI.h"
#include "analyse.h"
#include "chart.h"

#define SCENE_COUNT 5
#define EVENT_QUEUE_LENGTH 100



enum Event;

// 循环队列
enum Event EventQueue[EVENT_QUEUE_LENGTH];
uint8_t EventQueueTail = 0;
uint8_t EventQueueHead = 0;


typedef struct StyleSheet
{
	void (*ExecuteWhenEnter)();
	void (*ExecuteWhenPressKey)();
	void (*ExecuteWhenRollLeft)();
	void (*ExecuteWhenRollRight)();
	void (*ExecuteWhenRefresh)();
} StyleSheet;

StyleSheet SceneDisplayInfo, SceneSetFrequency, SceneSetSampleMode, SceneSetCursor, SceneSetChart;

StyleSheet SceneList[SCENE_COUNT];
uint8_t SceneIndex = 0;

void NullMethod(void)
{
}


// SceneDisplayInfo
void SceneDisplayInfoExecuteWhenEnter(void)
{
	LCD_Fill(0, 161, 240, 179, BLACK);
	// LCD_ShowString(120-(8*name_length)/2, 202, name, WHITE, BLACK, 16, 0);
	LCD_ShowString(120-(8*11)/2, 162, "DisplayInfo", WHITE, BLACK, 16, 0);
	LCD_Fill(0, 181, 240, 240, BLACK);
	
	LCD_ShowString(24, 182, "Vmax(V): ", WHITE, BLACK, 16, 0);
	LCD_ShowString(24, 202, "Vmin(V): ", WHITE, BLACK, 16, 0);
	LCD_ShowString(24, 222, "ATU: ", BLACK, WHITE, 16, 0);
}

void SceneDisplayInfoExecuteWhenRefresh(void)
{
	AnalyseVoltage();
	LCD_ShowFloatNum(120, 182, GetVmax(), 9, WHITE, BLACK, 16);
	LCD_ShowFloatNum(120, 202, GetVmin(), 9, WHITE, BLACK, 16);
	LCD_ShowIntNum(120, 222, GetAttenuationCoffient(), 9, WHITE, BLACK, 16);
}

void SceneDisplayInfoExecuteWhenRollLeft(void)
{
	switch (GetAttenuationCoffient())
	{
		case 2:
			break;
		case 5:
			SetAttenuationCoffient(2);
			break;
		case 10:
			SetAttenuationCoffient(5);
			break;
		default:
			break;
	}
}

void SceneDisplayInfoExecuteWhenRollRight(void)
{
	switch (GetAttenuationCoffient())
	{
		case 2:
			SetAttenuationCoffient(5);
			break;
		case 5:
			SetAttenuationCoffient(10);
			break;
		case 10:
			break;
		default:
			break;
	}
}

// SceneSetFrequency
void SceneSetFrequencyExecuteWhenEnter(void)
{
	LCD_Fill(0, 161, 240, 179, BLACK);
	LCD_ShowString(120-(8*12)/2, 162, "SetFrequency", WHITE, BLACK, 16, 0);
	LCD_Fill(0, 181, 240, 240, BLACK);
	
	LCD_ShowString(24, 200, "Frq(Hz): ", BLACK, WHITE, 16, 0);
	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
}

void SceneSetFrequencyExecuteWhenRollLeft(void)
{
//	uint32_t frq = GetSampleFrequency();
//	if (frq == 1) return;
//	
//	SetSampleFrequency(frq-1);
//	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
	uint8_t index = GetDelayUsIndex();
	if (index == 0) index = DelayUsListLength - 1;
	else index = (index-1) % DelayUsListLength;
	SetSampleFrequency(GetSampleFrequencyList(index));
	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
}

void SceneSetFrequencyExecuteWhenRollRight(void)
{
//	uint32_t frq = GetSampleFrequency();
//	SetSampleFrequency(frq+1);
//	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
	uint8_t index = GetDelayUsIndex();
	index = (index+1) % DelayUsListLength;
	SetSampleFrequency(GetSampleFrequencyList(index));
	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
}

//void SceneSetFrequencyExecuteWhenPressKey(void)
//{
//	uint8_t index = GetDelayUsIndex();
//	index = (index+1) % DelayUsListLength;
//	SetSampleFrequency(GetSampleFrequencyList(index));
//	LCD_ShowFloatNum(120, 200, GetSampleFrequency(), 9, WHITE, BLACK, 16);
//}



// SceneSetSampleMode
void SceneSetSampleModeExecuteWhenEnter(void)
{
	LCD_Fill(0, 161, 240, 179, BLACK);
	LCD_ShowString(120-(8*12)/2, 162, "SetSampleMode", WHITE, BLACK, 16, 0);
	LCD_Fill(0, 181, 240, 240, BLACK);
	
	LCD_ShowString(24, 200, "Current: ", BLACK, WHITE, 16, 0);
	switch (GetSampleMode())
	{
		case AUTO:
			LCD_ShowString(120, 200, "Auto", WHITE, BLACK, 16, 1);
			break;
		case SINGLE:
			LCD_ShowString(120, 200, "Single", WHITE, BLACK, 16, 1);
			break;
		default:
			break;
	}
	// LCD_ShowFloatNum(120, 200, GetSampleSampleMode(), 9, WHITE, BLACK, 16);
}


void SceneSetSampleModeExecuteWhenPressKey(void)
{
	// 更改采样模式
	switch (GetSampleMode())
	{
		case AUTO:
			SetSampleMode(SINGLE);
			LCD_Fill(0, 139, 120, 159, YELLOW);
			LCD_ShowString(120, 200, "Single", WHITE, BLACK, 16, 0);
			LCD_ShowString(60-3*8, 142, "SINGLE", BLACK, YELLOW, 16, 1);
			LCD_Fill(121, 139, 240, 159, RED);
			LCD_ShowString(180-28, 142, "RUNNING", WHITE, RED, 16, 1);
			SetCursor(GetCursor());	// SetCursor设置并绘制cursor
			break;
		case SINGLE:
			SetSampleMode(AUTO);
			LCD_Fill(0, 141, 120, 159, GREEN);
			LCD_ShowString(120, 200, "Auto  ", WHITE, BLACK, 16, 0);
			LCD_ShowString(60-2*8, 142, "AUTO", BLACK, GREEN, 16, 1);
			LCD_Fill(121, 139, 240, 159, RED);
			LCD_ShowString(180-28, 142, "RUNNING", BLACK, RED, 16, 1);
			DeleteCursor();	// 去掉cursor
			break;
		default:
			break;
	}
}


// SceneSetCursor
void SceneSetCursorExecuteWhenEnter(void)
{
	LCD_Fill(0, 161, 240, 179, BLACK);
	LCD_ShowString(120-(8*12)/2, 162, "SetCursor", WHITE, BLACK, 16, 0);
	LCD_Fill(0, 181, 240, 240, BLACK);
	
	if (GetSampleMode() == AUTO)
	{
		LCD_ShowString(120-23*4, 200, "Unavaiable in AUTO mode", BLACK, WHITE, 16, 0);
		return;
	}
		
	
	LCD_ShowString(24, 200, "Voltage(V): ", BLACK, WHITE, 16, 0);
	LCD_ShowFloatNum(120, 200, ADC2Voltage(*(GetSampleResult()+GetCursor())), 9, WHITE, BLACK, 16);
}
void SceneSetCursorExecuteWhenPressKey(void)
{
	if (GetSampleMode() == AUTO) return;
	SetCursor(GetCursor()+1);
	LCD_ShowFloatNum(120, 200, ADC2Voltage(*(GetSampleResult()+GetCursor())), 9, WHITE, BLACK, 16);
}

void SceneSetCursorExecuteWhenRollLeft(void)
{
	if (GetSampleMode() == AUTO) return;
	SetCursor(GetCursor()-5);
	LCD_ShowFloatNum(120, 200, ADC2Voltage(*(GetSampleResult()+GetCursor())), 9, WHITE, BLACK, 16);
}

void SceneSetCursorExecuteWhenRollRight(void)
{
	if (GetSampleMode() == AUTO) return;
	SetCursor(GetCursor()+5);
	LCD_ShowFloatNum(120, 200, ADC2Voltage(*(GetSampleResult()+GetCursor())), 9, WHITE, BLACK, 16);
}



// SceneSetChart
uint8_t SetChartMode = 0;

void SceneSetChartExecuteWhenEnter(void)
{
	LCD_Fill(0, 161, 240, 179, BLACK);
	LCD_ShowString(120-(8*12)/2, 162, "SetChart", WHITE, BLACK, 16, 0);
	LCD_Fill(0, 181, 240, 240, BLACK);
	
	SetChartMode = 0;
	
	LCD_ShowString(24, 182, "xOffset: ", BLACK, WHITE, 16, 0);
	LCD_ShowFloatNum(120, 182, (float)GetX_Offset()/FRAME_DIV_HEIGHT, 9, WHITE, BLACK, 16);
	LCD_ShowString(24, 202, "yOffset: ", WHITE, BLACK, 16, 0);
	LCD_ShowFloatNum(120, 202, (float)GetY_Offset()/FRAME_DIV_HEIGHT, 9, WHITE, BLACK, 16);
	LCD_ShowString(24, 222, "Scale: ", WHITE, BLACK, 16, 0);
	LCD_ShowFloatNum(120, 222, (float)GetScale(), 9, WHITE, BLACK, 16);
}

void SceneSetChartExecuteWhenRollLeft(void)
{
	switch (SetChartMode)
	{
		case 0:
			SetX_Offset(GetX_Offset()-(float)FRAME_DIV_WIDTH/5);
			LCD_ShowFloatNum(120, 182, (float)GetX_Offset()/FRAME_DIV_WIDTH, 9, WHITE, BLACK, 16);
			break;
		case 1:
			SetY_Offset(GetY_Offset()-(float)FRAME_DIV_HEIGHT/5);
			LCD_ShowFloatNum(120, 202, (float)GetY_Offset()/FRAME_DIV_HEIGHT, 9, WHITE, BLACK, 16);
			break;
		case 2:
			SetScaleIndex(GetScaleIndex()-1);
			LCD_ShowFloatNum(120, 222, (float)GetScale(), 9, WHITE, BLACK, 16);
			break;
		default:
			break;
	}
}

void SceneSetChartExecuteWhenRollRight(void)
{
	switch (SetChartMode)
	{
		case 0:
			SetX_Offset(GetX_Offset()+(float)FRAME_DIV_WIDTH/5);
			LCD_ShowFloatNum(120, 182, (float)GetX_Offset()/FRAME_DIV_WIDTH, 9, WHITE, BLACK, 16);
			break;
		case 1:
			SetY_Offset(GetY_Offset()+(float)FRAME_DIV_HEIGHT/5);
			LCD_ShowFloatNum(120, 202, (float)GetY_Offset()/FRAME_DIV_HEIGHT, 9, WHITE, BLACK, 16);
			break;
		case 2:
			SetScaleIndex(GetScaleIndex()+1);
			LCD_ShowFloatNum(120, 222, (float)GetScale(), 9, WHITE, BLACK, 16);
			break;
		default:
			break;
	}
}

void SceneSetChartExecuteWhenPressKey(void)
{
	SetChartMode = (SetChartMode+1) % 3;
	LCD_ShowString(24, 182, "xOffset: ", WHITE, BLACK, 16, 0);
	LCD_ShowString(24, 202, "yOffset: ", WHITE, BLACK, 16, 0);
	LCD_ShowString(24, 222, "Scale: ", WHITE, BLACK, 16, 0);
	switch (SetChartMode)
	{
		case 0:
			LCD_ShowString(24, 182, "xOffset: ", BLACK, WHITE, 16, 0);
			break;
		case 1:
			LCD_ShowString(24, 202, "yOffset: ", BLACK, WHITE, 16, 0);
			break;
		case 2:
			LCD_ShowString(24, 222, "Scale: ", BLACK, WHITE, 16, 0);
			break;
		default:
			break;
	}
}

void UI_init(void)
{
	// 先完成各界面的设置
	SceneDisplayInfo.ExecuteWhenEnter = &SceneDisplayInfoExecuteWhenEnter;
	SceneDisplayInfo.ExecuteWhenPressKey = &NullMethod;
	SceneDisplayInfo.ExecuteWhenRollLeft = &SceneDisplayInfoExecuteWhenRollLeft;
	SceneDisplayInfo.ExecuteWhenRollRight = &SceneDisplayInfoExecuteWhenRollRight;
	SceneDisplayInfo.ExecuteWhenRefresh = &SceneDisplayInfoExecuteWhenRefresh;
	SceneList[0] = SceneDisplayInfo;
	
	SceneSetFrequency.ExecuteWhenEnter = &SceneSetFrequencyExecuteWhenEnter;
	SceneSetFrequency.ExecuteWhenPressKey = &NullMethod;
	SceneSetFrequency.ExecuteWhenRollLeft = &SceneSetFrequencyExecuteWhenRollLeft;
	SceneSetFrequency.ExecuteWhenRollRight = &SceneSetFrequencyExecuteWhenRollRight;
	SceneSetFrequency.ExecuteWhenRefresh = &NullMethod;
	SceneList[1] = SceneSetFrequency;
	
	SceneSetSampleMode.ExecuteWhenEnter = &SceneSetSampleModeExecuteWhenEnter;
	SceneSetSampleMode.ExecuteWhenPressKey = &SceneSetSampleModeExecuteWhenPressKey;
	SceneSetSampleMode.ExecuteWhenRollLeft = &NullMethod;
	SceneSetSampleMode.ExecuteWhenRollRight = &NullMethod;
	SceneSetSampleMode.ExecuteWhenRefresh = &NullMethod;
	SceneList[2] = SceneSetSampleMode;
	
	SceneSetSampleMode.ExecuteWhenEnter = &SceneSetSampleModeExecuteWhenEnter;
	SceneSetSampleMode.ExecuteWhenPressKey = &SceneSetSampleModeExecuteWhenPressKey;
	SceneSetSampleMode.ExecuteWhenRollLeft = &NullMethod;
	SceneSetSampleMode.ExecuteWhenRollRight = &NullMethod;
	SceneSetSampleMode.ExecuteWhenRefresh = &NullMethod;
	SceneList[2] = SceneSetSampleMode;
	
	SceneSetCursor.ExecuteWhenEnter = &SceneSetCursorExecuteWhenEnter;
	SceneSetCursor.ExecuteWhenPressKey = &SceneSetCursorExecuteWhenPressKey;
	SceneSetCursor.ExecuteWhenRollLeft = &SceneSetCursorExecuteWhenRollLeft;
	SceneSetCursor.ExecuteWhenRollRight = &SceneSetCursorExecuteWhenRollRight;
	SceneSetCursor.ExecuteWhenRefresh = &NullMethod;
	SceneList[3] = SceneSetCursor;
	
	SceneSetChart.ExecuteWhenEnter = &SceneSetChartExecuteWhenEnter;
	SceneSetChart.ExecuteWhenPressKey = &SceneSetChartExecuteWhenPressKey;
	SceneSetChart.ExecuteWhenRollLeft = &SceneSetChartExecuteWhenRollLeft;
	SceneSetChart.ExecuteWhenRollRight = &SceneSetChartExecuteWhenRollRight;
	SceneSetChart.ExecuteWhenRefresh = &NullMethod;
	SceneList[4] = SceneSetChart;
	
	// 进入界面
	(*SceneList[SceneIndex].ExecuteWhenEnter)();
	
	LCD_Fill(0, 141, 120, 159, GREEN);
	LCD_ShowString(60-2*8, 142, "AUTO", BLACK, GREEN, 16, 1);
	LCD_Fill(121, 139, 240, 159, RED);
	LCD_ShowString(180-28, 142, "RUNNING", WHITE, RED, 16, 1);
}

void AppendEvent(enum Event event)
{
	// 默认不会队满
	EventQueue[EventQueueTail] = event;
	EventQueueTail = (EventQueueTail+1) % EVENT_QUEUE_LENGTH;
}

uint8_t GetEventQueueEmpty(void)
{
	return (EventQueueHead == EventQueueTail) ? 1 : 0;
}

enum Event GetEvent(void)
{
	// 出队
	enum Event event;
	event = EventQueue[EventQueueHead];
	EventQueueHead = (EventQueueHead+1) % EVENT_QUEUE_LENGTH;
	return event;
}

void ExecuteUIEvents(void)
{
	while (GetEventQueueEmpty()==0)
	{
		switch (GetEvent())
		{
			case Enter:
				SceneIndex = (SceneIndex+1) % SCENE_COUNT;
				(*SceneList[SceneIndex].ExecuteWhenEnter)();
				break;
			case PressKey:
				(*SceneList[SceneIndex].ExecuteWhenPressKey)();
				break;
			case RollLeft:
				(*SceneList[SceneIndex].ExecuteWhenRollLeft)();
				break;
			case RollRight:
				(*SceneList[SceneIndex].ExecuteWhenRollRight)();
				break;
			default:
				break;
		}
	}
}

void RefreshUI(void)
{
	(*SceneList[SceneIndex].ExecuteWhenRefresh)();
}
