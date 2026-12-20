---
layout: default
---

# Two-Axis Gimbal: Joystick-Controlled Motor Demonstration

**ME 5305 | [Add your name and team]**

[View the project repository](https://github.com/REPLACE-USERNAME/REPLACE-REPOSITORY)

<!-- Replace the link above with the URL of your own repository. -->

## Project overview

Our team developed a gimbal system that brings together custom electronics, embedded firmware, and a mechanical assembly. The intended system uses sensors and motors to control the gimbal's orientation. For the final demonstration, we focused on a working interaction between the joystick, microcontroller, and two motors.

In the demonstration, an STM32 read the joystick's two analog axes and used them to command the speed and direction of two brushless motors. The firmware ran this open-loop test for a set duration, then put the motor drivers to sleep.

**[Add a photo of the assembled gimbal here, with a short caption.]**

## How the system works

1. The joystick produces an analog voltage for each axis. The STM32's ADC converts those voltages to digital readings.
2. The firmware applies the measured joystick calibration and a center dead zone to create a command for each motor.
3. Each command sets the speed and direction of a rotating electrical field. The firmware generates three PWM signals for each motor, with phase offsets between them.
4. The motor-driver ICs use those signals to drive the three-phase motors attached to the gimbal.

The custom electronics include a microcontroller board, an interface board, and a motor-driver board. The motor drivers are configured over SPI; their fault outputs are checked by the firmware.

**[Add a system block diagram showing joystick → STM32 → motor drivers → motors and mechanical gimbal. Add the power connections and any other demonstrated components.]**

## Design and implementation

### Motor control

The demonstration used TI DRV8376S three-phase motor drivers. During initialization, the STM32 wrote the driver configuration over SPI and read it back before sending motor commands. The firmware generated three phase-shifted PWM duty-cycle commands. Changing the rate and direction of the commanded electrical field changed the motor's requested motion.

This was **open-loop control**: the firmware did not use a measured motor angle to correct the command. A centered joystick stopped the requested field from advancing; it did not necessarily remove motor torque.

### Joystick input

The two joystick axes were read through the ADC and mapped to normalized commands. We used measured center and travel values to calibrate the axes and included a dead zone around the center to avoid unintended movement from small variations in the reading.

### Electrical integration and rework

During bring-up, the motor-driver board needed rework to correct the connections involving the motor supply, VM, and the charge pump. Supply capacitors with insufficient voltage ratings were also replaced. **[Add a labeled schematic detail or photo showing the final repair, and identify whether the design files reflect the original or reworked board.]**

## Testing and results

| Test | Observation | What it established |
|---|---|---|
| 3.3 V regulator bring-up | 3.286 V measured with a 5 V input and a 50 mA supply limit | The regulator produced approximately 3.3 V under the recorded test conditions. |
| Boost regulator bring-up | 12.12 V measured at the 12 V test point during a no-motor test | The boost supply produced approximately 12 V under those conditions. |
| Motor-driver communication | Configuration register read back as 39 decimal (`0x0027`) after writing | The tested SPI configuration transaction succeeded. |
| Two-axis integration | Joystick inputs commanded the two motors in the timed demonstration. | The ADC, firmware, motor drivers, motors, and mechanical system were exercised together. |

**[Add test conditions and results from the final demonstration, including the test duration and any observations you want to emphasize.]**

## Demonstration video

**[Add a link or embed to your demonstration video here.]**

*What to watch for:* Moving the two joystick axes commands the corresponding motor responses. The test runs for a fixed duration and then places the drivers in sleep mode.

**[Confirm the video shows each of these behaviors and edit the caption to match what is visible.]**

## Limitations and next steps

- The final demonstration used a timed loop; the continuously running main-loop version was not the version demonstrated.
- Motor control was open-loop. Encoder feedback was not integrated into the demonstrated motor-control loop, and closed-loop position control was not demonstrated.
- IMU-based stabilization was not part of the final demonstration.
- [Add any mechanical, electrical, or integration limitations observed in the final test.]

A next step would be to integrate encoder feedback and develop a closed-loop position controller, followed by stabilization testing.

## Project files

The [project repository](https://github.com/REPLACE-USERNAME/REPLACE-REPOSITORY) contains the STM32 project and the electrical and mechanical design files. See its README for build, flashing, and hardware setup instructions.
