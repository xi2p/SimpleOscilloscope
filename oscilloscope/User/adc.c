#include "stm32f10x.h"                  // Device header
#include "pbdata.h"
#include "adc.h"
#include "lcd.h"

enum SAMPLE_MODE;
enum SAMPLE_MODE SampleMode;
uint8_t ADC_SINGLE_SAMPLED = 0;

void SetSampleMode(enum SAMPLE_MODE mode)
{
	SampleMode = mode;
	if (mode == SINGLE) ADC_SINGLE_SAMPLED = 0;
}

enum SAMPLE_MODE GetSampleMode(void)
{
	return SampleMode;
}

int16_t ADC_SampleResult[SAMPLE_POINTS_COUNT];


uint32_t DelayUsList[DelayUsListLength] = {10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000};
uint32_t SampleFrequencyList[DelayUsListLength] = {100000, 50000, 20000, 10000, 5000, 2000, 1000, 500, 200, 100, 50, 20, 10};
uint8_t DelayUsIndex = 1;

uint32_t DELAY_US;
uint32_t SampleFrequency;

uint8_t ADC_Index = 0;
uint8_t ADC_SAMPLING = 0;
uint8_t INTERRUPT_ADC = 0;

void Timer_Init(void)
{
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
//	TIM_InternalClockConfig(TIM2);
//	
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//	TIM_TimeBaseInitStructure.TIM_Period = 10000 -1;
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 7200 - 1;
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
//	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
//	
//	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
//	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
//	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	
//	NVIC_Init(&NVIC_InitStructure);
//	
//	TIM_Cmd(TIM2, ENABLE);
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = DELAY_US - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72-1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);

}

void AD_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;
	ADC_InitStructure.ADC_NbrOfChannel = 1;
	ADC_Init(ADC1, &ADC_InitStructure);
	
	ADC_Cmd(ADC1, ENABLE);
	
	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
	
	DELAY_US = DelayUsList[DelayUsIndex];
	SampleFrequency = SampleFrequencyList[DelayUsIndex];
	Timer_Init();
	
}

uint16_t ADC_GetValue(void)
{
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	return ADC_GetConversionValue(ADC1);
}

//void ADC_Sample(void)
//{
//	ADC_SAMPLING = 1;
//	
//	if (SampleMode == AUTO || (SampleMode == SINGLE && ADC_SINGLE_SAMPLED==0))
//	{
//		for (uint8_t i=0; i<SAMPLE_POINTS_COUNT; i++)
//		{
//			ADC_SampleResult[i] = 0;
//		}
//		
//		for (uint8_t i=0; i<SAMPLE_POINTS_COUNT; i++)
//		{
//			if (INTERRUPT_ADC == 1)
//			{
//				INTERRUPT_ADC = 0;
//				ADC_SAMPLING = 0;
//				return;
//			}
//			ADC_SampleResult[i] = ADC_GetValue();
//			delay_us(DELAY_US);
//		}
//		if (INTERRUPT_ADC == 1)
//			{
//				INTERRUPT_ADC = 0;
//				ADC_SAMPLING = 0;
//				return;
//			}
//		if (SampleMode == SINGLE)
//		{
//			ADC_SINGLE_SAMPLED = 1;
//			LCD_Fill(121, 139, 240, 159, GREEN);
//			LCD_ShowString(180-2*8, 142, "FREE", BLACK, GREEN, 16, 1);
//		}
//	}
//	
//	ADC_SAMPLING = 0;
//}
void ADC_Sample(void)
{
	ADC_SAMPLING = 1;
	
	if (SampleMode == AUTO || (SampleMode == SINGLE && ADC_SINGLE_SAMPLED==0))
	{
		for (uint8_t i=0; i<SAMPLE_POINTS_COUNT; i++)
		{
			ADC_SampleResult[i] = 0;
		}
		ADC_Index = 0;
		TIM_Cmd(TIM2, ENABLE);
		while (ADC_Index < SAMPLE_POINTS_COUNT);
		
		if (INTERRUPT_ADC == 1)
			{
				INTERRUPT_ADC = 0;
				ADC_SAMPLING = 0;
//				return;
			}
		if (SampleMode == SINGLE)
		{
			ADC_SINGLE_SAMPLED = 1;
			LCD_Fill(121, 139, 240, 159, GREEN);
			LCD_ShowString(180-2*8, 142, "FREE", BLACK, GREEN, 16, 1);
		}
	}
	
	ADC_SAMPLING = 0;
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
		ADC_SampleResult[ADC_Index] = ADC_GetValue();
		ADC_Index++;
		if (ADC_Index == SAMPLE_POINTS_COUNT)
		{
			TIM_Cmd(TIM2, DISABLE);
		}
	}
	
}
int16_t* GetSampleResult(void)
{
	return ADC_SampleResult;
}

uint32_t GetDelayUs(void)
{
	return DELAY_US;
}

void SetDelayUs(uint32_t value)
{
	DELAY_US = value;
}

uint32_t GetSampleFrequency(void)
{
	return SampleFrequency;
}

void SetSampleFrequency(uint32_t value)
{
	SampleFrequency = value;
	for (uint8_t i=0; i<DelayUsListLength; i++)
	{
		if (value == SampleFrequencyList[i])
		{
			DelayUsIndex = i;
			DELAY_US = DelayUsList[i];
			Timer_Init();
			return;
		}
	}
//	if (value < SampleFrequencyList[DelayUsListLength-1] || value > SampleFrequencyList[0]) return;
//	SampleFrequency = value;
//	DELAY_US = (int)(1000000.0/value);
//	for (uint8_t i=0; i<DelayUsListLength-1; i++)
//	{
//		if (value <= SampleFrequencyList[i] && value > SampleFrequencyList[i+1])
//		{
//			DelayUsIndex = i;
//			return;
//		}
//	}
//	DelayUsIndex = DelayUsListLength - 1;
}

void InterruptADC(void)
{
	TIM_Cmd(TIM2, DISABLE);
	ADC_Index = SAMPLE_POINTS_COUNT;
	INTERRUPT_ADC = 1;
	
}

uint8_t GetSampling(void)
{
	return ADC_SAMPLING;
}

uint32_t GetDelayUsList(uint8_t index)
{  
	return DelayUsList[index];  
}  
  
uint32_t GetSampleFrequencyList(uint8_t index) 
{  
	return SampleFrequencyList[index];  
}  
  
uint8_t GetDelayUsIndex(void)
{  
    return DelayUsIndex;  
}  

  
void SetDelayUsIndex(uint8_t value)
{  
    if (value < 10)
	{ 
        DelayUsIndex = value;  
    }  
}
