/*
 * button.cpp
 *
 *  Created on: Dec 2, 2026
 *      Author: hally
 */
#include "button.h"

Button::Button(void){

};
//initializes button values, GPIOB, GPIO_PIN_2, 20
Button::Button(GPIO_TypeDef* _port, uint32_t _pin, uint32_t _db_ms){
	this->port 	= _port;
	this->pin	= _pin;
	this->db_ms 	= _db_ms;

	this->state = READY;
	this->pressEvent = false;
};

//called on HAL_EXTI_RegisterCallback, handles logic for signalling a pressed button
void Button::onInterrupt(){
	if (this->state == READY){
		this->start_time = HAL_GetTick();
		this->state = PRESS_LOCKOUT;
		this->pressEvent = true;
	}
};

//updates state of the button
void Button::update(){
	if(this->state == PRESS_LOCKOUT){
		if(HAL_GetTick() - this->start_time >= this->db_ms){
			this->state = WAIT_FOR_RELEASE;
		}
	}
	else if(this->state == WAIT_FOR_RELEASE){
		if(HAL_GPIO_ReadPin(this->port, this->pin) == GPIO_PIN_SET){
			this->start_time = HAL_GetTick();
			this->state = RELEASE_LOCKOUT;
		}
	}
	else if(this->state == RELEASE_LOCKOUT){
		if(HAL_GetTick() - this->start_time >= this->db_ms){
			this->state = READY;
		}
	}
}


bool Button::pressed(){
	if(this->pressEvent == true){
		this->pressEvent = false;
		return true;
	}
	else{
		return false;
	}
}

