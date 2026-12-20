/*
 * led.cpp
 *
 *  Created on: Dec 15, 2026
 *      Author: hally
 */
#include <led.h>
#include "stm32f4xx_hal_gpio.h"

LED::LED(GPIO_TypeDef* _port, uint16_t _pin){
	this->port 	= _port;
	this->pin 	= _pin;
}


void LED::on(){
	HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
}

void LED::off(){
	HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
}


