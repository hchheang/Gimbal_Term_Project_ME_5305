---

layout: default

title: Testing

---



# Testing and Bring-Up

Before implementing demonstratable code, I had to confirm that the components on the board were operating as intended. Testing procedures, results, and actions taken to address any issues are outlined below for the following systems.

## Power-up and Supply Checks

The first test was to see if the microcontroller PCB could properly support the power rails used to power the STM32 microcontroller and the BLDC motors. The PCB design intentionally isolated both power regulators and included LED indicators on the outputs of the regulators. 

The initial test was done using the bench power supply set to a 5V supply with a 50mA current limit, well below the current ratings of the regulators. The following data was collected for all power rails isolated.

| Test | Expected Result | Measured Result |
| --- | --- | --- |
| Isolated 3.3V Rail | ~3.3V | 3.286V |
| VBAT Voltage | Match Power Supply(~5V) | 4.994V(matches) |
| LEDs On | ON | ON |

Following this test, I realized the boost regulator LED was significantly brighter than the LDO regulator indicator LED. A quick check on the schematic revealed that if the boost regulator EN pin had been connected with a jumper, the LED s resistor would have exceeded its power rating. For that reason, this resistor was removed and the LED pathway was not kept for the final design. After adding the jumpers to the 3V3 rail and EN pin for the boost regulator, the following data was taken for the 5V, 50mA supply. 

| Test | Expected Result | Measured Result |
| --- | --- | --- |
| 3.3V Rail | ~3.3V | 3.286V|
| VBAT Voltage | Match Power Supply(~5V) | 4.976V(matched) |
| 12V Rail | ~12V | 12.12V |

Testing confirmed that power was being properly supplied to the board. 

## Debug Connections and GPIO/ADC Configurations

The next test included confirming that the in-class ST-Link could actually flash code to the microcontroller. A simple test was performed by building code and debugging in the IDE to see if the ST-Link to MCU connection was acknowledged. Once this test was successful, I moved on to testing some simple code for GPIO pins. 

![stlink with the mcu](images/st_link_with_mcu.png)

*ST-Link connection to the microcontroller board*

An early test with one of our components was button response read by a GPIO. This test involved experimenting with various debounce times to see how short this period could be for the button press to properly update an ON_FLG variable. The shortest time I tested was a 10ms debounce interval for the first rising edge to stabilize at HIGH and from the first LOW reading to a stable LOW reading. This test was conducted for various GPIO pins around the pinouts to verify their functionality on the MCU. 

Next was to test the ADC1 and access information from its various channels. The components requiring ADC readings are the joystick, battery level reader, and current sensing for the motor drivers. For an early test of switching between channels, I just tested the for the joystick and battery reader. With simple reading working, I then needed to tune the joystick to have a deadzone for the joystick center position and its associated range of counts from the ADC. The final deadzone  range implemented was 1600-2200 ADC counts.


| Trial | X-Center Counts | X Max | X Min |
| --- | --- | --- | --- | 
| 1 | 1888 | 3153 | 381 |
| 2 | 1653 | 3136 | 383 |
| 3 | 1647 | 3152 | 372 |
| 4 | 1890 | 3203 | 358 |
| 5 | 1800 | 3143 | 378 |
| --- | --- | --- | --- | 
| Trial | Y-Center Counts | Y Max | Y Min |
| --- | --- | --- | --- | 
| 1 | 2182 | 3298 | 834 |
| 2 | 2189 | 3431 | 866 |
| 3 | 2122 | 3431 | 811 |
| 4 | 2193 | 3476 | 810 |
| 5 | 2189 | 3482 | 804 |

A successful implementation of the Interface PCB components was carried out with the buttons changing which pattern the LEDs displayed and confirming the NRST/Reset button reset the sequence.

## Motor Driver Bring-up and Repairs

Testing for the motor drivers included bring up, writing and reading on SPI, and setting the drivers to 3X PWM mode. An initial double check of the PCB schematic revealed that the bulk capacitor for the power supply rail was rated at 6.3V which was too low for the 12V supply. This capacitor was replaced by a through-hole 10uF, 50V capacitor with its legs soldered to the capacitor pads. Following this fix, a supplied 12V to the board did not reveal any shorts or unexpected failures by inspection.

I then did a short test to check that SPI could properly write and read data on the motor driver. I wanted to check the PWM Control Register 1 on the driver to set the driver to 3x PWM but ran unexpected register values. I checked the signals being exchanged using the oscilloscope and when nothing seemed amiss, I realized I had placed a capacitor on the wrong spot between the CP and VM pins. To remedy that, I severed the connection from CP to 12V, shorted the connections between VM and 12V, then used some wires and similar capacitors to repair it. After the repair, the PWM configuration register read back as 0x0027 (39 decimal), matching the value written. This verified the configuration transaction for the tested driver; it did not by itself verify motor motion.

![SPI Oscilloscope Readings](images/cs_and_read_osc.png)

*Green: chip select signal, yellow: MOSI (MCU to driver), blue: SPI clock.*

![CP and VM Cap Issue](images/cp_vm_issue_cap.png)

*Identified issue with the capacitor placement.*

![Cutting the trace](images/trace_surgery.png)

*Cutting the trace to disconnect CP and 12V.*

![Final fix implementation](images/final_cap_soln.png)

*Final implementation of both capacitor fixes.*

After the fixes, I could see expected register values and write to them to set the driver to 3x PWM mode. I could successfully turn a motor using these drivers!

## Final Integrated Demonstrations
The final implementation included reading joystick values from the ADC and commanding the corresponding motor in open-loop control. See the overview page for demonstrated implementation as a result of the above tests. 


## Incomplete Tests
Encoder feedback integration and closed-loop testing

IMUs

Limit Switches

Current Sensing





