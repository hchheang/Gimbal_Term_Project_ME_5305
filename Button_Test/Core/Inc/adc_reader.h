/*
 * adc_reader.h
 *
 *  Created on: Dec 3, 2026
 *      Author: hally
 */

#ifndef INC_ADC_READER_H_
#define INC_ADC_READER_H_
#include "stm32f4xx_hal.h"
#include <stdint.h>

bool readAdcChannel(ADC_HandleTypeDef* adc,
                    uint32_t channel,
                    uint32_t& result);


#endif /* INC_ADC_READER_H_ */
