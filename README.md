# Gimbal\_Term\_Project\_ME\_5305

\# Two-Axis Joystick-Controlled Gimbal



Portfolio Link: https://hchheang.github.io/Gimbal_Term_Project_ME_5305/



This is a term project that aimed to produce a three-axis iPhone gimbal

able to balance user motion as well as switch modes to a joystick actuated mode. 

The system was designed to include the mechanically 3D printed gimbal, custom

PCBs and STM32 microcontroller, limit switches, magnetic encoders, BLDC motors,

6-axis IMUs, LED indicators, user-interface buttons, and potentiometer joystick.



The final demonstration ran a timed, open-loop control sequence for two motors:

the microcontroller read two joystick axes through ADC1 and used those

inputs to command the speed and direction of two motors. The test ran

for a prescribed duration and then put the motor drivers to sleep. The sequence

could be reset using the reset button. 



======================================================================



\## Demonstrated Functionality



\- Read two joystick axes through the STM32 ADC.

\- Convert the joystick readings into normalized commands.

\- Use each command to control the speed and direction of a brushless

&#x20; motor through three PWM phase signals.

\- Configure the motor drivers over SPI and check their fault signals.

\- Stop the drivers at the end of the timed test.



This demonstration used open-loop control. The encoder readings were

not used for feedback in the demonstrated motor-control loop, and

closed-loop position control and IMU-based stabilization were not part of

the final demonstration.



\## Repository Contents

Button\_Test: Folder containing the STM32 project and code

Electrical: Fusion design files for PCBs 

Mechanical: Fusion design files for gimbal mechanical



The mechanical and PCB `.f3z` archives can be uploaded to Autodesk Fusion

to inspect the associated designs.



======================================================================



\## Hardware Overview



Microcontroller: STM32F411VCT6

Motor drivers: TI DRV8376S three-phase motor drivers

Motors: 4015 three-phase brushless DC motors

User interface: Two-axis analog joystick, Push-buttons

Custom electronics: Microcontroller board, motor-driver breakout

&#x20; board, and interface board

Power: A 3.3 V rail for the microcontroller and a boost-regulated

&#x20; 12 V motor-driver supply

Battery: 2S LiPo Battery



======================================================================



Tested board revision: December 15, 2026 Revision



\### Hardware Rework


The motor-driver board was reworked to correct the 12 V, VM, and

charge-pump connections. Underrated motor-driver supply capacitors were

replaced, and the boost-regulator indicator resistor was removed. The 

Fusion PCB files do not show this change.



Additionally, the boost regulator LED power-on indicator was 

connected to a resistor of too low resistance. This resistor

was removed to eliminate this electrical branch and the LED

does not operate. The Fusion PCB files do not show this change.



\## Software and Dependencies



\- STM32CubeIDE 2.2.0, with the included CubeMX configuration

\- STM32F4 HAL and CMSIS

\- ST-LINK programmer/debugger

\- Autodesk Fusion for viewing the design archives



The project includes additional subsystem drivers and test code. Only

joystick ADC and open-loop motor control were integrated into the final

demonstration.



\## Build and Run



1\. Clone or download this repository.

2\. In STM32CubeIDE, select \*\*File → Import → General → Existing Projects

&#x20;  into Workspace\*\* and select `Button\_Test`.

3\. Build the project and flash it to the STM32F411VCT6 using an ST-LINK.

4\. Connect the boards, joystick, and motors according to the schematics

&#x20;  and wiring files.

5\. Connect the 2S LiPo Battery to the Microcontroller Board.

6\. Center the joystick and run the program. Each joystick axis commands

&#x20;  the speed and direction of a motor. After 10 seconds, the shared

&#x20;  `nSLEEP` signal puts the motor drivers to sleep.



\##Startup behavior:



On startup, the motors are armed and ready to reply to joystick input. 

After 10 seconds, the motors will stop. To run the timed sequence again

press the reset button (top button) on the handle to reset the program

and run the motors for another 10 seconds.



======================================================================



\## Testing and Limitations



During bring-up, the 3.3 V rail measured 3.286 V and the boost output

measured 12.12 V under the recorded no-motor test conditions. The

ST-LINK connection, joystick ADC readings, button, LEDs, battery-reader

conversion, and motor-driver configuration were tested. The final

demonstration showed two-axis joystick-controlled motor movement.



The demonstration used a timed, open-loop test. Encoder feedback,

closed-loop position control, and IMU-based stabilization were not

integrated into the demonstrated motor-control loop.

