/*
 * adc_reader.cpp
 *
 *  Created on: Dec 3, 2026
 *      Author: hally
 */
#include <adc_reader.h>

bool readAdcChannel(ADC_HandleTypeDef* adc, uint32_t channel, uint32_t& result){
	ADC_ChannelConfTypeDef config = {}; 			//creates a channel config

	config.Channel = channel;						//selects channel
	config.Rank = 1;								//puts channel in first position in regular conversion sequence
	config.SamplingTime = ADC_SAMPLETIME_3CYCLES;	//uses same sampling time in setup

	if (HAL_ADC_ConfigChannel(adc, &config) != HAL_OK) {
		return false; 								//checks if the sampling was handled properly
	}
	if (HAL_ADC_Start(adc) != HAL_OK) {
	    return false;								//checks if start of ADC was handled properly
	}
	if (HAL_ADC_PollForConversion(adc, 1) != HAL_OK) {
	    HAL_ADC_Stop(adc);
	    return false;								//checks if still polling the data, BLOCKS this function
	}
	result = HAL_ADC_GetValue(adc);
	return HAL_ADC_Stop(adc) == HAL_OK;
}

