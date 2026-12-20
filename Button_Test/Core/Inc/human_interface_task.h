/*
 * human_interface_task.h
 *
 *  Created on: Dec 15, 2026
 *      Author: hally
 */

#ifndef INC_HUMAN_INTERFACE_TASK_H_
#define INC_HUMAN_INTERFACE_TASK_H_
#include <button.h>
#include "joystick_axis.h"

enum HIT_State{
	ENABLED,
	DISABLED
};

class HMI_Task{
private:
	Button&		button;
	Joystick_Axis&	xAxis;
	Joystick_Axis&	yAxis;

	float		xDesiredDeg;
	float		yDesiredDeg;
	float		maxSpeedDegPerSec;
	uint32_t 	prevTime;

	bool&		battFlag;
	bool&		onFlag;

	HIT_State	state;
public:
	HMI_Task(Button& _button,
			Joystick_Axis& _xAxis,
			Joystick_Axis& _yAxis,
			uint32_t _prevTime,
			bool& _battFlag,
			bool& _onFlag);
	void run();
};


#endif /* INC_HUMAN_INTERFACE_TASK_H_ */
