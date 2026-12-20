/*
 * batt_reader.cpp
 *
 *  Created on: Dec 3, 2026
 *      Author: hally
 */
#include <batt_reader.h>
#include "adc_reader.h"

Batt_Reader::Batt_Reader(){

}

Batt_Reader::Batt_Reader(ADC_HandleTypeDef* _adc, uint32_t _channel){
	this->adc 		= _adc;
	this->channel 	= _channel;
	this->counts 	= 0;
}


bool Batt_Reader::ADC_status(){
	return readAdcChannel(this->adc, this->channel, this->counts);
}

uint32_t Batt_Reader::getCounts(){
	return counts;
}
