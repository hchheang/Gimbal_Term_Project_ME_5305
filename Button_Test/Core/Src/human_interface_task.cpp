/*
 * human_interface_task.cpp
 *
 *  Created on: Dec 15, 2026
 *      Author: hally
 */
#include <human_interface_task.h>

HMI_Task::HMI_Task(Button& _button,
					Joystick_Axis& _xAxis,
					Joystick_Axis& _yAxis,
					uint32_t _prevTime,
					bool& _battFlag,
					bool& _onFlag):
					button(_button),
					xAxis(_xAxis),
					yAxis(_yAxis),
					xDesiredDeg(0.0f),
					yDesiredDeg(0.0f),
					maxSpeedDegPerSec(30.0f),
					prevTime(_prevTime),
					battFlag(_battFlag),
					onFlag(_onFlag),
					state(DISABLED){

	onFlag 				= false;

}

void HMI_Task::run(){
	button.update();
	bool buttonPressed = button.pressed();

	switch(state){
		case DISABLED:
			onFlag = false;

			//if the button was pressed and the battery is ok
			if(buttonPressed && !battFlag){
				state 	= ENABLED;
				onFlag 	= true;
				prevTime = HAL_GetTick(); //starting point
			}
			break;

		case ENABLED:
			//if battery is low and button is pressed, disable
			if (buttonPressed || battFlag){
				state = DISABLED;
				onFlag = false;
			}
			//if not disabled, proceed to check joystick readings
			else{
				//calculate time elapsed(dt)
				uint32_t currTime = HAL_GetTick();
				float dtSeconds = (currTime - prevTime)/1000.0f;
				prevTime = currTime;

				//Joystick readings
				if(xAxis.getCounts()){
					float xPosition = xAxis.pos();

					xDesiredDeg += xPosition * maxSpeedDegPerSec * dtSeconds;
				}
				if(yAxis.getCounts()){
					float yPosition = yAxis.pos();

					yDesiredDeg += yPosition * maxSpeedDegPerSec * dtSeconds;
				}
			}
			break;
	}
}

