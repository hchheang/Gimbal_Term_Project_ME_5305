/*
 * motor.h
 *
 *  Created on: Dec 14, 2026
 *      Author: hally
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_
#include "stm32f4xx_hal.h"

class Motor{
private:
	TIM_HandleTypeDef* 	timer;
	SPI_HandleTypeDef*		spi;

	//Chip Select
	GPIO_TypeDef* 	csPort;
	uint16_t			csPin;

	//Fault Reading
	GPIO_TypeDef* 	faultPort;
	uint16_t			faultPin;

	float 			electricalAngle;
	bool				ready;
	bool				transfer(uint8_t tx[3], uint8_t rx[3]);
public:
	Motor(TIM_HandleTypeDef* _timer,
			SPI_HandleTypeDef* _spi,
			GPIO_TypeDef* _csPort,
			uint16_t _csPin,
			GPIO_TypeDef* _faultPort,
			uint16_t _faultPin);
	bool begin();
	bool preparePWM();
	bool faultActive();
	bool setDuty(float dutyA, float dutyB, float dutyC);
	bool updateOpenLoop(float command, float dt);
	void on();
	void off();
};

#endif /* INC_MOTOR_H_ */
