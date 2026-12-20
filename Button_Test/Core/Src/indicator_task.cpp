/*
 * indicator.cpp
 *
 *  Created on: Dec 14, 2026
 *      Author: hally
 */
#include <indicator_task.h>
#include "led.h"

Indicator_Task::Indicator_Task(LED& _greenLED,
							LED& _redLED,
							bool& _onFlag,
							bool& _battFlag,
							bool& _faultFlag):
							greenLED(_greenLED),
							redLED(_redLED),
							onFlag(_onFlag),
							battFlag(_battFlag),
							faultFlag(_faultFlag){
	this->blinkOn 			= false;
	this->state 				= IDLE;
	this->lastToggleTime 	= 0;

}

void Indicator_Task::run(){
	Indicator_State newState;

	//set newState based on flags
	if(faultFlag){
		newState = FAULT;
	}
	else if(battFlag){
		newState = BATT_LOW;
	}
	else if(onFlag){
		newState = ACTIVE;
	}
	else{
		newState = IDLE;
	}

	uint32_t currTime = HAL_GetTick();

	//Reset timing for new state
	if(newState!=state){
		state 			= newState;
		blinkOn 			= true;
		lastToggleTime 	= currTime;
	}

	//toggle blinking for blinking states if interval is complete
	if(state == ACTIVE || state == FAULT){
		if((currTime - lastToggleTime)>=BLINK_INTERVAL_MS){
			blinkOn = !blinkOn;
			lastToggleTime = currTime;
		}
	}

	switch(state){

	//Steady Green LED if OFF, but no FAULT or BATTFLG
	case IDLE:
		greenLED.on();
		redLED.off();
		break;

	//Only green LED blinking if ON
	case ACTIVE:
		if(blinkOn){
			greenLED.on();
			redLED.off();
		}
		else{
			greenLED.off();
			redLED.off()	;
		}
		break;

	//Steady Red LED if BATTFLG, but no FAULT
	case BATT_LOW:
		greenLED.off();
		redLED.on();
		break;

	//Blinking Red LED if FAULT
	case FAULT:
		if(blinkOn){
			redLED.on();
			greenLED.off();
		}
		else{
			redLED.off();
			greenLED.off();
		}
	}
}


