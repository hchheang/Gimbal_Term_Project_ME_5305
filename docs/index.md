---
layout: default
title: Overview
---

# Two-Axis Gimbal Project

Welcome to my ME 5305 project portfolio. In the Fall 2026 term, I designed an iPhone gimbal that has the capabilities to balance three axes run by BLDC gimbal motors and allow the user to switch to joystick mode, where two axes could be run by user input. Unfortunately, the original set of goals for this project was not achieved, but some demonstratable functions were ready by the end of the term.


## Demonstration

Two-axis joystick demonstration: Watch how joystick input commands the two motor axes. The firmware reads and normalizes the joystick ADC values, then generates open-loop motor commands during a timed test. Encoder feedback and stabilization were not part of this demonstration.


[Watch the gimbal demonstration](https://youtube.com/shorts/pFN1IA4APmU)


In this demonstration, I am running code that just accepts joystick ADC counts, normalizes them into a speed from 1 to -1, then varies the motor request in open-loop control. Find the STM32 Project files, Fusion PCB files, and Fusion CAD files in my GitHub Repository linked below:


[Gimbal Term Project ME 5305](https://github.com/hchheang/Gimbal_Term_Project_ME_5305)


The following pages are meant to outline the full process for the gimbal project this term. 


[Design](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/design.html)

[Firmware](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/firmware.html)

[Testing](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/testing.html)

[Bom & Pinouts](https://hchheang.github.io/Gimbal_Term_Project_ME_5305/reference.html)





