#ifndef __ANALYSE_H__
#define __ANALYSE_H__

#define VOLTAGE_REFERENCE 3.3			// 必须有小数点！！！
#define VOLTAGE_WHEN_ADC_ZERO -2.51		// 必须有小数点！！！

void SetAttenuationCoffient(uint8_t value);
uint8_t GetAttenuationCoffient(void);

enum Wave{SIN_WAVE, RECTANGULATR_WAVE, TRIANGLE_WAVE};
float GetVmax(void);
float GetVmin(void);
uint32_t GetSingalFrequency(void);

void AnalyseVoltage(void);
float ADC2Voltage(uint16_t value);
#endif
