/*
 * batt_reader.h
 *
 *  Created on: Dec 3, 2026
 *      Author: hally
 */

#ifndef INC_BATT_READER_H_
#define INC_BATT_READER_H_
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_adc.h"
#include <stdint.h>

class Batt_Reader{
private:
	ADC_HandleTypeDef*	adc;
	uint32_t				channel;
	uint32_t				counts;
public:
	Batt_Reader();
	Batt_Reader(ADC_HandleTypeDef* _adc, uint32_t _channel);
	bool ADC_status();
	uint32_t getCounts();

};


#endif /* INC_BATT_READER_H_ */
