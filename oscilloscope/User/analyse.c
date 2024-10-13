#include "stm32f10x.h"                  // Device header
#include "adc.h"
#include "analyse.h"

float Vmax, Vmin;
uint32_t SingalFrequency;
enum Wave;

float GetVmax(void) { return Vmax; }
float GetVmin(void) { return Vmin; }
uint32_t GetSingalFrequency(void) { return SingalFrequency; }


uint8_t AttenuationCoeffient = 2;		// µç×èÍøÂçË¥¼õ±ÈÀý

void SetAttenuationCoffient(uint8_t value)
{
	AttenuationCoeffient = value;
}

uint8_t GetAttenuationCoffient(void)
{
	return AttenuationCoeffient;
}

float ADC2Voltage(uint16_t value)
{
	return (VOLTAGE_WHEN_ADC_ZERO + VOLTAGE_REFERENCE / 4096 * value) * AttenuationCoeffient;
}


void AnalyseVoltage(void)
{
	int16_t *SampleResult = GetSampleResult();
	uint16_t ADC_ValueMax = 0; 
	uint16_t ADC_ValueMin = 4096;
	// uint8_t ADC_ValueMaxIndex = 0;
	// uint8_t ADC_ValueMinIndex = 0;
	
	for (uint8_t i=0; i<SAMPLE_POINTS_COUNT; i++)
	{
		if (*(SampleResult+i) > ADC_ValueMax)
		{
			ADC_ValueMax = *(SampleResult+i);
			// ADC_ValueMaxIndex = i;
		}
		if (*(SampleResult+i) < ADC_ValueMin)
		{
			ADC_ValueMin = *(SampleResult+i);
			// ADC_ValueMinIndex = i;
		}
	}
	
	Vmin = ADC2Voltage(ADC_ValueMin);
	Vmax = ADC2Voltage(ADC_ValueMax);
	
}


