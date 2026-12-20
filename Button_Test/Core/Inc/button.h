/*
 * button.h
 *
 *  Created on: Dec 2, 2026
 *      Author: hally
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_gpio.h"
#include <stdint.h>

enum ButtonState{
	READY,
	PRESS_LOCKOUT,
	WAIT_FOR_RELEASE,
	RELEASE_LOCKOUT
};

class Button{
private:
	GPIO_TypeDef*			port;
	uint32_t 				pin;  			//2
	uint32_t					db_ms;			//interval to account for signal bounce
	uint32_t					start_time;		//time at which first rising edge sensed

	volatile ButtonState		state;			//informs task obj as to what the button's doing
	volatile bool			pressEvent;		//flag for if pressed

public:
	Button(void);
	Button(GPIO_TypeDef* _port, uint32_t _pin, uint32_t _db_ms);
	void onInterrupt();
	void update();
	bool pressed();
};



#endif /* INC_BUTTON_H_ */
