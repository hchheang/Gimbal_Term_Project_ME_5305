---

layout: default

title: Design

---



# System Design

## Design Goal

The goal of this project was to develop a motorized gimbal that could
control the orientation of a mounted payload. The project aimed to 
provide a stable, controllable platform for an iPhone camera as the 
supporting structure moved.Our design combined a mechanical gimbal, 
brushless motors, sensors, a user interface, and custom electronics 
controlled by an STM32 microcontroller.

The intended system would use sensor feedback to control orientation.
For the final demonstration, we focused on integrating the joystick,
microcontroller, motor drivers, and two motors using open-loop control.
In the final test, joystick inputs were converted into motor commands 
that moved two axes of the mechanical assembly. Sensor-based 
stabilization was not demonstrated.

![Gimbal Render](images/gimbal_render.png)


## Initial Design Requirements

The following targets were used during initial component selection.
They describe the intended system, not performance verified during
the final demonstration.

| Parameter | Initial target or assumption |
|---|---:|
| Tracked-object speed | 1.3–1.8 m/s |
| Tracking distance used for calculation | 5 ft (1.524 m) |
| Angular accuracy target | ±1° |
| Proposed control-loop rate | 500 Hz |
| Maximum calculated angular speed | 1.18 rad/s (67.7°/s) |

The final demonstration focused on open-loop, joystick-controlled motion
of two motors. It did not verify the proposed tracking speed, angular
accuracy, or closed-loop control rate.


## Mechanical Design

The mechanical assembly was designed to support the gimbal's moving
axes and transmit motion from the motors to the payload. Motors were 
placed on each rotating axis to reduce the required torque to move 
the mounted camera. Motors are attached through existing threaded 
holes on each face of the motor. The design included three motors 
for the intended system. The final demonstration used two motor axes.

## Manufacturing and Assembly Plan

The system was designed around separate mechanical parts and three
custom electronics boards. The general manufacturing and assembly
sequence was:

1. 3D print the mechanical components and use heat-set inserts for 
   threaded mounting features for the motors, sensors, and electronics.
2. Order the microcontroller, motor-driver, and
   interface boards from JLCPCB PCBA service.
3. Install connectors and any components requiring hand soldering.
4. Mount the boards, motors, and sensors in the mechanical assembly.
5. Connect power and signal wiring between the boards and components.
6. Perform power-rail checks and subsystem tests before integrating the
   motors.

The assembled motor-driver board required rework during bring-up.
Capacitors were replaced, and the VM and charge-pump connections were
corrected before motor testing. Details and photographs are provided on
the [Testing page](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/testing.html).


## Motor and Sensor Selection

### Brushless Motors

The gimbal design uses three 4015 three-phase brushless DC motors. The
motors provide motion for the gimbal axes, with each motor connected to
a dedicated three-phase motor driver with FOC compatibility. The defining
characteristic was the high-torque feature specifically for gimbal 
actuation. I was less concerned with the motor speed. 

### Encoder Selection

Magnetic rotary encoders were included in the design to measure angular
position for the intended feedback controller. The AS5600 encoder
provides a 12-bit position reading: 4,096 counts per revolution, or
approximately 0.088 degrees per count at the encoder.

To estimate the required motion, the initial design calculations
considered an object moving at 1.8 m/s at a distance of 5 ft (1.524 m).
Assuming motion perpendicular to the line of sight, this produces an
estimated angular speed of:

**1.8 m/s ÷ 1.524 m = 1.18 rad/s ≈ 67.7 degrees/s**

At the proposed 500 Hz control-loop rate, the angle would change by
approximately **0.135 degrees per update** at that speed. The encoder's
nominal resolution was therefore a useful starting point for the
±1-degree system accuracy target.

Encoder resolution alone does not establish system accuracy. Sensor
error, magnet alignment, encoder placement, and mechanical backlash
would also affect the measured position. Encoder communication was
tested separately, but encoder feedback was not integrated into the
final demonstrated motor-control loop.

Each encoder was mounted on-axis of each motor. The motors were designed
to interface directly with a pre-designed PCB for these encoders, 
so implementation was easy.

### Inertial Measurement Units

The system design included two inertial measurement units (IMUs) to
provide motion measurements for the intended gimbal-control system.
The intended sensor locations were at the yaw rotation axis and the 
end effector, allowing the system to provide the controller with real
orientation feedback to allow the gimbal to balance.

The IMUs were part of the intended feedback architecture. IMU-based
stabilization was not demonstrated in the final test.

## Electrical Design

The electronics were divided among three custom boards:

- **Microcontroller board:** contains the STM32, power circuitry, and
  connections to the other system components.
- **Motor-driver board:** contains the three-phase motor drivers and
  connections to the motors.
- **Interface board:** contains buttons and LEDs

Dividing the electronics among boards helped the team package the
components within the mechanical assembly and organize the motor-driver
and user-interface circuitry.

### System Interfaces

The diagram below shows the major components and their connections to
the microcontroller.

![System interface diagram](images/wiring_diagram.png)

*System interface diagram showing the intended three-axis architecture.
The final demonstration used joystick input and two motor-driver
channels.*

The STM32 reads analog signals through its ADC, generates motor PWM
signals through timer channels, and communicates with peripheral
devices through serial interfaces. Each encoder has an I²C connection,
while the motor drivers share an SPI bus and have individual control
signals.

The diagram shows the broader system architecture. Encoder and IMU
feedback were not integrated into the demonstrated motor-control loop.

### Power Distribution

The system uses a 3.3 V rail for the microcontroller and logic
circuitry and a boost-regulated 12 V rail for the motor drivers. The
input power source is from a 2S LiPo battery and XT-60 and XT-30 
power connectors provide power for the separate motor driver board,
which would require high current draw with three motors.

The 3.3 V LDO regulator and the boost converter were selected for
different roles: the LDO supplies lower-voltage logic, while the boost
converter provides the higher-voltage motor supply.

For the LDO, a first estimate of power dissipation is the voltage drop
across the regulator multiplied by its output current:

**P_LDO ≈ (V_in − V_out) × I_out**

For a 5 V input and 3.3 V output, the voltage drop is 1.7 V. The
estimated power dissipation therefore depends on the current drawn from
the 3.3 V rail. For conservative calculations I assumed the highest possible
current draw from this rail (150mA) which gives a maximum of 0.255W power
dissipated. With a junction-to-board characterization parameter of 37.5 C/W,
that gives a maximum junction temperature of 34.56 C.

Boost-converter losses depend on the load and conversion efficiency.
Those losses are distributed among the converter and surrounding
components, including the inductor. The boost regulator was selected 
based on its specified operating limits and the expected input voltage and load.

The supply measurements taken during bring-up are documented on the
[Testing page](testing.html).

### Motor-Driver Selection

The motor-driver board uses TI DRV8376S three-phase motor drivers. Each
driver accepts PWM commands from the STM32 and controls the corresponding
brushless motor.

The drivers were selected with future field-oriented control (FOC) in
mind. Their PWM control modes and current-sense outputs provide interfaces
that an external microcontroller can use as part of a feedback-based
motor controller.

For the final demonstration, the drivers were configured for 3x PWM
operation. The STM32 generated three phase-shifted PWM commands for each
motor. This demonstrated test was open-loop; it did not implement FOC or
use measured motor current and position in a feedback controller.

During bring-up, the motor-driver board required capacitor replacement
and rework to correct the VM and charge-pump connections. The
[Testing page](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/testing.html) describes the issue and checks performed
after the repair.

## Communication and Timing

The design uses I²C for encoder communication and SPI to configure and
read the motor drivers. The following estimates helped assess whether
the interfaces were reasonable for the proposed architecture.

| Interface | Purpose | Preliminary timing estimate |
|---|---|---|
| Encoder I²C | Read the encoder's 12-bit angle value | A typical two-byte register read requires approximately 45 clock cycles. At an example 400 kHz bus rate, this is approximately 112.5 µs, excluding overhead. |
| Motor-driver SPI | Write and read driver configuration registers | Each demonstrated transfer used 24 clock cycles. At 500 kbit/s, clocking one transfer takes approximately 48 µs, excluding overhead. |
| Motor-driver PWM | Command the motor phases | STM32 timer channels generate the PWM signals. |

The proposed 500 Hz control loop would have a 2 ms period. These
interface estimates provide an initial timing comparison, but they do
not include all software overhead, sensor latency, or control
calculations. The final demonstration did not verify a 500 Hz
closed-loop update rate.

For SPI initialization, the firmware used three-byte transactions to
write and read the motor-driver configuration:

```cpp
// Write the tested configuration, then request a register read.
uint8_t writeTx[3] = {0x40, 0x00, 0x27};
uint8_t readTx[3]  = {0x41, 0x00, 0x00};
```

The firmware checked the readback before accepting motor commands. The
[Testing page](testing.html) shows the register-readback result.

## User Input

A two-axis analog joystick provides the user input. The STM32 reads
each axis using its ADC. The firmware maps the measured values to
normalized motor commands using measured joystick calibration values
and a center dead zone.

In the final demonstration, joystick position commanded the speed and
direction of two motors in an open-loop test. The
[Firmware page](firmware.html) explains how these commands were
converted into motor PWM signals.

## Debug Considerations

Considering that I would need to test bring-up of individual components, 
I implemented a way to isolate the 3V3 and 12V rails. A 2-pin header was 
placed between the LDO to the MCU board 3V3 rail so I could confirm the
battery and regulator were supplying a steady 3V3 before letting it power 
the MCU directly. Similarly, the boost regulator has an isolation header
between VBAT and the EN pin that would allow it to start supplying 12V. 

Other considerations included test points and LED indicators. Test points
were added for power rails and SPI and I2C signals. This made it easy
to test signals using an oscilloscope and multimeter.

## Design Files

The electrical and mechanical design files are available in the
[project repository](https://github.com/hchheang/Gimbal_Term_Project_ME_5305).
The [References page](reference.html) contains the bill of materials
and microcontroller pinout.


