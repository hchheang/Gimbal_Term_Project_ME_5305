/*
 * joystick_axis.h
 *
 *  Created on: Dec 4, 2026
 *      Author: hally
 */

#ifndef INC_JOYSTICK_AXIS_H_
#define INC_JOYSTICK_AXIS_H_
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_adc.h"
#include <stdint.h>

class Joystick_Axis{
private:
	ADC_HandleTypeDef*		adc;
	uint32_t				channel;
	uint32_t				counts;
public:
	Joystick_Axis();
	Joystick_Axis(ADC_HandleTypeDef* _adc, uint32_t _channel);
	bool getCounts();
	float pos();
};



#endif /* INC_JOYSTICK_AXIS_H_ */
