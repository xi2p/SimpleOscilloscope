#ifndef __AD_H_
#define __AD_H_

#include "stm32f10x.h"                  // Device header

#define SAMPLE_POINTS_DIV_COUNT 6
#define SAMPLE_POINTS_COUNT_PER_DIV 32
#define SAMPLE_POINTS_COUNT SAMPLE_POINTS_DIV_COUNT*SAMPLE_POINTS_COUNT_PER_DIV

#define DelayUsListLength 13

enum SAMPLE_MODE{AUTO, SINGLE};
void SetSampleMode(enum SAMPLE_MODE mode);
enum SAMPLE_MODE GetSampleMode(void);

void AD_Init(void);
uint16_t ADC_GetValue(void);
void ADC_Sample(void);
int16_t* GetSampleResult(void);
void SetDelayUs(uint32_t value);
uint32_t GetSampleFrequency(void);
void SetSampleFrequency(uint32_t value);
void InterruptADC(void);
uint8_t GetSampling(void);
uint32_t GetSampleFrequencyList(uint8_t index);
uint32_t GetDelayUsList(uint8_t index);
uint8_t GetDelayUsIndex(void);
void SetDelayUsIndex(uint8_t value);
#endif
