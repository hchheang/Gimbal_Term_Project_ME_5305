/*
 * led.h
 *
 *  Created on: Dec 15, 2026
 *      Author: hally
 */

#ifndef INC_LED_H_
#define INC_LED_H_
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_gpio.h"

class LED{
private:
	GPIO_TypeDef* 	port;
	uint16_t			pin;

public:
	LED(GPIO_TypeDef* _port, uint16_t _pin);
	void on();
	void off();

};


#endif /* INC_LED_H_ */
