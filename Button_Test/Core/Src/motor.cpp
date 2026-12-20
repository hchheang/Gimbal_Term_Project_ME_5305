/*
 * motor.cpp
 *
 *  Created on: Dec 14, 2026
 *      Author: hally
 */
#include <motor.h>
#include "stm32f4xx_hal_tim.h"
#include <math.h>

Motor::Motor(TIM_HandleTypeDef* _timer,
		SPI_HandleTypeDef* _spi,
		GPIO_TypeDef* _csPort,
		uint16_t _csPin,
		GPIO_TypeDef* _faultPort,
		uint16_t _faultPin):
		timer(_timer),
		spi(_spi),
		csPort(_csPort),
		csPin(_csPin),
		faultPort(_faultPort),
		faultPin(_faultPin)
		{
	this->ready = false;
	this->electricalAngle = 0.0f;

}

bool Motor::transfer(uint8_t tx[3], uint8_t rx[3]){
	HAL_GPIO_WritePin(csPort, csPin, GPIO_PIN_RESET);

	HAL_StatusTypeDef result = HAL_SPI_TransmitReceive(spi, tx, rx, 3, 10);
	HAL_GPIO_WritePin(csPort, csPin, GPIO_PIN_SET);

	return (result == HAL_OK);
}

bool Motor::faultActive(){
	return HAL_GPIO_ReadPin(faultPort, faultPin)==GPIO_PIN_RESET;
}

// Getting Motor Driver Ready
bool Motor::begin() {
    ready = false;

    //Array for data MCU will transmit, writhe 0x27 to register 0x20
    uint8_t writeTx[3] = {0x40, 0x00, 0x27};
    //Array for data received at same time
    uint8_t writeRx[3] = {};

    //second transaction to read from register 0x20
    uint8_t readTx[3] = {0x41, 0x00, 0x00};
    uint8_t readRx[3] = {};

    // Put chip select in its inactive state.
    HAL_GPIO_WritePin(csPort, csPin, GPIO_PIN_SET);

    	//check if in fault state
    if (faultActive()) {
        return false;
    }

    // Write the configuration we tested, if transfer not successful
    // then return false
    if (!transfer(writeTx, writeRx)) {
        return false;
    }

    HAL_Delay(1);  // Separate the two SPI
    // transactions, if successful then bytes are in readRx

    if (!transfer(readTx, readRx)) {
        return false;
    }

    //combines last 2 received bytes into 16-bit register value
    uint16_t readback =
        (static_cast<uint16_t>(readRx[1]) << 8) | readRx[2];

    //check if it does give 0x0027 or fault - if either is true then failed
    if (readback != 0x0027 || faultActive()) {
    	return false;
    }

    ready = true;
    return true;
}

bool Motor::preparePWM() {

    // Set equal initial compare values on all three channels.
    uint32_t midpoint = (__HAL_TIM_GET_AUTORELOAD(timer) + 1U) / 2U;

    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_1, midpoint);
    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_2, midpoint);
    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_3, midpoint);

    // Start the channels while the motor drivers are asleep.
    if (HAL_TIM_PWM_Start(timer, TIM_CHANNEL_1) != HAL_OK) {
        return false;
    }

    if (HAL_TIM_PWM_Start(timer, TIM_CHANNEL_2) != HAL_OK) {
        HAL_TIM_PWM_Stop(timer, TIM_CHANNEL_1);
        return false;
    }

    if (HAL_TIM_PWM_Start(timer, TIM_CHANNEL_3) != HAL_OK) {
        HAL_TIM_PWM_Stop(timer, TIM_CHANNEL_1);
        HAL_TIM_PWM_Stop(timer, TIM_CHANNEL_2);
        return false;
    }

    return true;
}

bool Motor::setDuty(float dutyA, float dutyB, float dutyC) {
    if (!ready || faultActive()) {
        return false;
    }

    // Reject values outside the allowed range, including NaN.
    if (!(dutyA >= 0.0f && dutyA <= 1.0f) ||
        !(dutyB >= 0.0f && dutyB <= 1.0f) ||
        !(dutyC >= 0.0f && dutyC <= 1.0f)) {
        return false;
    }

    uint32_t period = __HAL_TIM_GET_AUTORELOAD(timer) + 1U;

    uint32_t compareA = static_cast<uint32_t>(dutyA * period);
    uint32_t compareB = static_cast<uint32_t>(dutyB * period);
    uint32_t compareC = static_cast<uint32_t>(dutyC * period);

    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_1, compareA);
    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_2, compareB);
    __HAL_TIM_SET_COMPARE(timer, TIM_CHANNEL_3, compareC);

    return true;
}

bool Motor::updateOpenLoop(float command, float dt) {
    const float TWO_PI = 6.2831853f;
    const float maxElectricalHz = 10.0f;
    const float amplitude = 0.1f;

    // Reject invalid commands and unusually long update gaps.
    if (!(command >= -1.0f && command <= 1.0f) ||
        !(dt >= 0.0f && dt <= 0.1f)) {
        return false;
    }

    float electricalHz = command * maxElectricalHz;

    // Advance this motor object's stored field angle.
    electricalAngle += TWO_PI * electricalHz * dt;

    // Keep the angle from growing indefinitely.
    electricalAngle = fmodf(electricalAngle, TWO_PI);

    float dutyA = 0.5f + amplitude * sinf(electricalAngle);
    float dutyB = 0.5f + amplitude *
                  sinf(electricalAngle - TWO_PI / 3.0f);
    float dutyC = 0.5f + amplitude *
                  sinf(electricalAngle + TWO_PI / 3.0f);

    return setDuty(dutyA, dutyB, dutyC);
}

//Wakes up all motor drivers
void Motor::on(){
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_SET);
	HAL_Delay(10);
}

//Puts all drivers to sleep
void Motor::off(){;
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_RESET);
	HAL_Delay(10);
}
