/*
 * indicator_task.h
 *
 *  Created on: Dec 15, 2026
 *      Author: hally
 */

#ifndef INC_INDICATOR_TASK_H_
#define INC_INDICATOR_TASK_H_
#include "stm32f4xx_hal.h"
#include "led.h"

enum Indicator_State{
	IDLE,
	ACTIVE,
	BATT_LOW,
	FAULT
};

class Indicator_Task{
private:
	Indicator_State	state;
	LED&				greenLED;
	LED&				redLED;

	bool&			onFlag;
	bool&			battFlag;
	bool&			faultFlag;

	uint32_t			lastToggleTime;
	bool				blinkOn;

	static constexpr uint32_t BLINK_INTERVAL_MS = 500;
public:
	Indicator_Task(LED& _greenLED,
			LED& _redLED,
			bool& _onFlag,
			bool& _battFlag,
			bool& _faultFlag);
	void run();

};



#endif /* INC_INDICATOR_TASK_H_ */
