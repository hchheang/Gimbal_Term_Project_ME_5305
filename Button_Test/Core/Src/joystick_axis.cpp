/*
 * joystick_axis.cpp
 *
 *  Created on: Dec 4, 2026
 *      Author: hally
 */
#include <joystick_axis.h>
#include "adc_reader.h"

Joystick_Axis::Joystick_Axis(){

}

Joystick_Axis::Joystick_Axis(ADC_HandleTypeDef* _adc, uint32_t _channel){
	this->adc 		= _adc;
	this->channel	= _channel;
}

bool Joystick_Axis::getCounts(){
	return readAdcChannel(this->adc, this->channel, this->counts);
}

float Joystick_Axis::pos(){
	float value = static_cast<float>(this->counts);

	const float minimum = 370.0f;
	const float deadzoneLow = 1600.0f;
	const float deadzoneHigh = 2200.0f;
	const float maximum = 3150.0f;

	if (value <= minimum) {
	    return -1.0f;
	}
	else if (value < deadzoneLow) {
	    return (value - deadzoneLow) / (deadzoneLow - minimum);

	}
	else if (value <= deadzoneHigh) {
	    return 0.0f;
	}
	else if (value < maximum) {
	    return (value - deadzoneHigh) / (maximum - deadzoneHigh);
	}
	else {
	    return 1.0f;
	}
}


