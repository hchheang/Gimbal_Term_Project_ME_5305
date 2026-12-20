---

layout: default

title: Design

---



# Firmware Implementation

## Overview

The firmware was developed in C++ using STM32CubeIDE and the STM32 HAL.
It was organized into classes for individual components, including the
joystick and motor drivers. The intended full control block diagram is 
shown below.

!(Firmware block diagram)[images/block_diagram.png]


For the final demonstration, the firmware:

1. Initialized the STM32 peripherals and created the motor and joystick
   objects.
2. Woke the motor drivers and called `begin()` for drivers 3 and 2.
3. Prepared the PWM outputs for both motors.
4. Read both joystick axes and updated the corresponding motor commands
   for up to 10 seconds.
5. Ended the test early if a fault or read/update error occurred.
6. Called `motor3.off()` to put the shared drivers to sleep.
The demonstration used open-loop control: encoder measurements were not
used to correct the motor commands.

## Firmware Architecture

The main components used in the demonstrated test were:

| Component | Responsibility |
|---|---|
| `Joystick_Axis` | Read an ADC channel and convert its count to a calibrated position command |
| `Motor` | Configure a motor driver and update its three PWM outputs |
| Main test loop | Read the joystick, update both motors, and monitor for errors |

The project also contains code for other components developed during
the project, including [list the additional drivers that are present in
the uploaded firmware]. Their inclusion in the repository does not mean
they were all integrated into the final demonstration.

[Add a program-flow diagram showing initialization, joystick reading,
motor updates, fault checks, and the timed shutdown.]

## Drivers and Tasks

The firmware was organized into classes and helper functions to separate
hardware access from higher-level behavior.

| Driver or task | File | Purpose | Use in final demonstration |
|---|---|---|---|
| ADC reader | `adc_reader.cpp` | Configures an ADC channel, starts a conversion, and returns the measured count. | Used by the joystick axes. |
| Joystick axis | `joystick_axis.cpp` | Reads an ADC count and maps it to a normalized command with a center dead zone. | Used to command both motors. |
| Motor | `motor.cpp` | Configures the motor driver over SPI, checks its fault signal, and generates open-loop PWM commands. | Used to control motors 2 and 3. |
| Battery reader | `batt_reader.cpp` | Uses the ADC reader to acquire and store a battery-channel count. | Not used in the final motor test. |
| Button | `button.cpp` | Detects button press events and uses timed states to manage debouncing. | Not used in the final motor test. |
| LED | `led.cpp` | Turns an LED GPIO output on or off. | Not used in the final motor test. |
| Indicator task | `indicator_task.cpp` | Selects LED behavior based on on, low-battery, and fault flags. | Not used in the final motor test. |
| Human-interface task | `human_interface_task.cpp` | Combines button and joystick inputs to manage an enabled state and calculate requested angles. | Not used in the final motor test. |

The motor demonstration used the ADC reader, joystick-axis class, and
motor class together. The remaining files were developed for other
subsystems or the intended architecture; their presence does not mean
they were integrated into the final demonstration.

## Joystick Input

Each joystick axis produces an analog voltage. The STM32 ADC converts
that voltage into a digital count, which the `Joystick_Axis` class maps
to a normalized command.

The mapping uses measured joystick values and a center dead zone. The
dead zone makes small variations around the centered position produce a
zero command.

In the demonstrated test, the X and Y axes were read separately from the
shared ADC:

```cpp
Joystick_Axis xAxis(&hadc1, ADC_CHANNEL_10);
Joystick_Axis yAxis(&hadc1, ADC_CHANNEL_11);
```

The normalized joystick command determines the requested electrical
field speed and direction. A positive or negative command reverses the
direction of the field, while a command near zero stops the field from
advancing.

```float xCommand = xAxis.pos();
float yCommand = yAxis.pos();

motor2.updateOpenLoop(xCommand, dt);
motor3.updateOpenLoop(yCommand, dt);
```

## Motor-Driver Initialization

The STM32 communicates with each DRV8376S driver over SPI. Before
commanding motor motion, the firmware writes the tested configuration
and reads the register back.

```cpp
// Write the tested configuration to register 0x20.
uint8_t writeTx[3] = {0x40, 0x00, 0x27};

// Request a read of register 0x20.
uint8_t readTx[3] = {0x41, 0x00, 0x00};
```

Each transfer uses a chip-select signal to address the intended driver.
The firmware checks the returned register value and the driver's fault
signal before reporting that initialization succeeded.

The `0x0027` readback and the motor-driver bring-up process are shown on
the [Testing page](testing.html).

## Open-Loop Motor Control

The demonstrated motor-control method generates three PWM duty-cycle
commands separated by 120 electrical degrees. The joystick command
controls the rate and direction at which the requested electrical angle
advances.

The following excerpt shows the calculation used during development:

```cpp
float electricalHz = command * maxElectricalHz;

// Advance the requested electrical angle.
angle += TWO_PI * electricalHz * dt;

// Generate three phase-shifted duty-cycle commands.
float dutyA = 0.5f + amplitude * sinf(angle);
float dutyB = 0.5f + amplitude * sinf(angle - TWO_PI / 3.0f);
float dutyC = 0.5f + amplitude * sinf(angle + TWO_PI / 3.0f);
```

Here:

- `command` is the normalized joystick request.
- `maxElectricalHz` sets the maximum requested electrical-field speed.
- `dt` is the elapsed time since the previous update.
- `amplitude` sets how far each duty command varies around 50%.

The motor class writes the requested duties to timer compare registers,
which control the PWM outputs connected to the motor driver.

This is an open-loop command: the firmware advances a requested
electrical angle without measuring whether the motor has followed it.
It is not a closed-loop position controller or field-oriented controller.

## Fault Checks and Test Shutdown

The demonstrated test ran for up to 10 seconds. During each pass, the
firmware checked both motor-driver fault signals, read the joystick axes,
and updated the motor commands.

The loop could end early if a driver reported a fault, an ADC read
failed, or a motor update failed. A `stopReason` variable recorded which
type of condition ended the test.

After the timed loop ended, the code called `motor3.off()` to put the
shared drivers to sleep. The program then entered an empty `while (1)`
loop.

## Other Firmware Development

Additional components were developed or tested separately during the
project:

- **Encoder:** An AS5600 angle reading was tested over I²C. Encoder
  feedback was not integrated into the demonstrated motor-control loop.
- **Battery monitoring:** Battery-reading code was developed and tested
  separately. [Confirm its final status in the uploaded project.]
- **Buttons and LEDs:** Button and indicator functionality were
  developed or tested separately. [Confirm which code is present and
  what was tested.]

These components provide a starting point for future integration, but
their presence in the repository does not imply they were part of the
final motor demonstration.

## Limitations and Future Work

The final demonstration used a timed test loop rather than the intended
continuously running implementation. The motors were controlled
open-loop from joystick input, with no encoder or IMU feedback in the
demonstrated loop.

Future work could integrate encoder measurements, develop and tune a
closed-loop position controller, and incorporate the intended sensor
and user-interface functionality.



