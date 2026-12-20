---

layout: default

title: BOM & Pinouts

---



# Pinouts
<!-- PinOuts worksheet: original row order and values, columns A–D. -->
<p>Last Update: 2026-10-22<br>Microcontroller: STM32F411VCT6 (LQFP100)</p>
<table>
  <thead>
    <tr>
      <th>Pin</th>
      <th>ID</th>
      <th>Use</th>
      <th>Device Port ID</th>
    </tr>
  </thead>
  <tbody>
    <tr><td>1</td><td>PE2</td><td>SPI4_SCK</td><td>IMU SPI</td></tr>
    <tr><td>2</td><td>PE3</td><td>GPIO  Out</td><td>LED1</td></tr>
    <tr><td>3</td><td>PE4</td><td>GPIO Out</td><td>LED2</td></tr>
    <tr><td>4</td><td>PE5</td><td>SPI4_MISO</td><td>IMU SPI</td></tr>
    <tr><td>5</td><td>PE6</td><td>SPI4_MOSI</td><td>IMU SPI</td></tr>
    <tr><td>6</td><td>VBAT</td><td>3V3</td><td>-</td></tr>
    <tr><td>7</td><td>PC13</td><td></td><td></td></tr>
    <tr><td>8</td><td>PC14</td><td>LSE IN</td><td>LSE</td></tr>
    <tr><td>9</td><td>PC15</td><td>LSE OUT</td><td>LSE</td></tr>
    <tr><td>10</td><td>VSS</td><td>GND</td><td>-</td></tr>
    <tr><td>11</td><td>VDD</td><td>3V3</td><td>-</td></tr>
    <tr><td>12</td><td>PH0-OSC_IN</td><td>HSE IN</td><td>HSE</td></tr>
    <tr><td>13</td><td>PH1-OSC_OUT</td><td>HSE OUT</td><td>HSE</td></tr>
    <tr><td>14</td><td>NRST</td><td>RESET CIRCUIT</td><td>B1</td></tr>
    <tr><td>15</td><td>PC0</td><td>ADC1_IN10</td><td>TJ1 x-axis</td></tr>
    <tr><td>16</td><td>PC1</td><td>ADC1_IN11</td><td>TJ2 y-axis</td></tr>
    <tr><td>17</td><td>PC2</td><td>ADC1_IN12</td><td>Battery Reader</td></tr>
    <tr><td>18</td><td>PC3</td><td>ADC1_IN13</td><td>MC1_SOA</td></tr>
    <tr><td>19</td><td>VDD</td><td>3V3</td><td>-</td></tr>
    <tr><td>20</td><td>VSSA/VREF-</td><td>GND</td><td>-</td></tr>
    <tr><td>21</td><td>VREF+</td><td>3V3</td><td>-</td></tr>
    <tr><td>22</td><td>VDDA</td><td>3V3</td><td>-</td></tr>
    <tr><td>23</td><td>PA0-WKUP</td><td></td><td></td></tr>
    <tr><td>24</td><td>PA1</td><td>ADC1_IN1</td><td>MC1_SOB</td></tr>
    <tr><td>25</td><td>PA2</td><td>ADC1_IN2</td><td>MC1_SOC</td></tr>
    <tr><td>26</td><td>PA3</td><td>ADC_IN3</td><td>MC2_SOA</td></tr>
    <tr><td>27</td><td>VSS</td><td>GND</td><td>-</td></tr>
    <tr><td>28</td><td>VDD</td><td>3V3</td><td>-</td></tr>
    <tr><td>29</td><td>PA4</td><td>ADC1_IN4</td><td>MC2_SOB</td></tr>
    <tr><td>30</td><td>PA5</td><td>SPI1_SCK</td><td>SCK</td></tr>
    <tr><td>31</td><td>PA6</td><td>ADC1_IN6</td><td>MC2_SOC</td></tr>
    <tr><td>32</td><td>PA7</td><td>ADC1_IN7</td><td>MC3_SOA</td></tr>
    <tr><td>33</td><td>PC4</td><td></td><td></td></tr>
    <tr><td>34</td><td>PC5</td><td></td><td></td></tr>
    <tr><td>35</td><td>PB0</td><td>ADC1_IN8</td><td>MC3_SOB</td></tr>
    <tr><td>36</td><td>PB1</td><td>ADC1_IN9</td><td>MC3_SOC</td></tr>
    <tr><td>37</td><td>PB2</td><td>GPIO in</td><td>B2</td></tr>
    <tr><td>38</td><td>PE7</td><td></td><td></td></tr>
    <tr><td>39</td><td>PE8</td><td></td><td></td></tr>
    <tr><td>40</td><td>PE9</td><td>TIM1_CH1</td><td>MC1_INHA</td></tr>
    <tr><td>41</td><td>PE10</td><td></td><td></td></tr>
    <tr><td>42</td><td>PE11</td><td>TIM1_CH2</td><td>MC1_INHB</td></tr>
    <tr><td>43</td><td>PE12</td><td></td><td></td></tr>
    <tr><td>44</td><td>PE13</td><td>TIM1_CH3</td><td>MC1_INHC</td></tr>
    <tr><td>45</td><td>PE14</td><td>GPIO Out</td><td>nSLEEP</td></tr>
    <tr><td>46</td><td>PE15</td><td>GPIO Out</td><td>MC1_nSCS</td></tr>
    <tr><td>47</td><td>PB10</td><td>I2C2_SCL</td><td></td></tr>
    <tr><td>48</td><td>VCAP_1</td><td>CAP1/GND</td><td>-</td></tr>
    <tr><td>49</td><td>VSS</td><td>GND</td><td>-</td></tr>
    <tr><td>50</td><td>VDD</td><td>3V3</td><td>-</td></tr>
    <tr><td>51</td><td>PB12</td><td>GPIO In</td><td>LS1</td></tr>
    <tr><td>52</td><td>PB13</td><td>GPIO In</td><td>LS2</td></tr>
    <tr><td>53</td><td>PB14</td><td>GPIO In</td><td>LS3</td></tr>
    <tr><td>54</td><td>PB15</td><td>GPIO In</td><td>MC1_nFAULT</td></tr>
    <tr><td>55</td><td>PD8</td><td></td><td></td></tr>
    <tr><td>56</td><td>PD9</td><td></td><td></td></tr>
    <tr><td>57</td><td>PD10</td><td>GPIO Out</td><td>MC2_nSCS</td></tr>
    <tr><td>58</td><td>PD11</td><td>GPIO In</td><td>MC2_nFAULT</td></tr>
    <tr><td>59</td><td>PD12</td><td>TIM4_CH1</td><td>MC3_INHA</td></tr>
    <tr><td>60</td><td>PD13</td><td>TIM4_CH2</td><td>MC3_INHB</td></tr>
    <tr><td>61</td><td>PD14</td><td>TIM4_CH3</td><td>MC3_INHC</td></tr>
    <tr><td>62</td><td>PD15</td><td></td><td></td></tr>
    <tr><td>63</td><td>PC6</td><td>TIM3_CH1</td><td>MC2_INHA</td></tr>
    <tr><td>64</td><td>PC7</td><td>TIM3_CH2</td><td>MC2_INHB</td></tr>
    <tr><td>65</td><td>PC8</td><td>TIM_CH3</td><td>MC2_INHC</td></tr>
    <tr><td>66</td><td>PC9</td><td>I2C3_SDA</td><td></td></tr>
    <tr><td>67</td><td>PA8</td><td>I2C3_SCL</td><td></td></tr>
    <tr><td>68</td><td>PA9</td><td>USART1</td><td>Debug (TX)</td></tr>
    <tr><td>69</td><td>PA10</td><td>USART1</td><td>Debug (RX)</td></tr>
    <tr><td>70</td><td>PA11</td><td>GPIO Out</td><td>MC3_nSCS</td></tr>
    <tr><td>71</td><td>PA12</td><td>GPIO In</td><td>MC3_nFAULT</td></tr>
    <tr><td>72</td><td>PA13</td><td>SWDIO</td><td>Debug</td></tr>
    <tr><td>73</td><td>VCAP_2</td><td>CAP2/GND</td><td>-</td></tr>
    <tr><td>74</td><td>VSS</td><td>GND</td><td>-</td></tr>
    <tr><td>75</td><td>VDD</td><td>3V3</td><td>-</td></tr>
    <tr><td>76</td><td>PA14</td><td>SWCLK</td><td>Debug</td></tr>
    <tr><td>77</td><td>PA15</td><td>GPIO_EXTI15</td><td>IMU1_INT1</td></tr>
    <tr><td>78</td><td>PC10</td><td>GPIO Out</td><td>IMU1_chip select</td></tr>
    <tr><td>79</td><td>PC11</td><td>GPIO_EXTI11</td><td>IMU2_INT1</td></tr>
    <tr><td>80</td><td>PC12</td><td>GPIO Out</td><td>IMU2_chip select</td></tr>
    <tr><td>81</td><td>PD0</td><td></td><td></td></tr>
    <tr><td>82</td><td>PD1</td><td></td><td></td></tr>
    <tr><td>83</td><td>PD2</td><td></td><td></td></tr>
    <tr><td>84</td><td>PD3</td><td></td><td></td></tr>
    <tr><td>85</td><td>PD4</td><td></td><td></td></tr>
    <tr><td>86</td><td>PD5</td><td></td><td></td></tr>
    <tr><td>87</td><td>PD6</td><td></td><td></td></tr>
    <tr><td>88</td><td>PD7</td><td></td><td></td></tr>
    <tr><td>89</td><td>PB3</td><td>SWO</td><td>Debug</td></tr>
    <tr><td>90</td><td>PB4</td><td>SPI1_MISO</td><td>MISO/SDO</td></tr>
    <tr><td>91</td><td>PB5</td><td>SPI1_MOSI</td><td>MOSI/SDI</td></tr>
    <tr><td>92</td><td>PB6</td><td>12C1_SCL</td><td></td></tr>
    <tr><td>93</td><td>PB7</td><td>12C1_SDA</td><td></td></tr>
    <tr><td>94</td><td>BOOT0</td><td>RESET CIRCUIT</td><td>-</td></tr>
    <tr><td>95</td><td>PB8</td><td></td><td></td></tr>
    <tr><td>96</td><td>PB9</td><td>I2C2_SDA</td><td></td></tr>
    <tr><td>97</td><td>PE0</td><td></td><td></td></tr>
    <tr><td>98</td><td>PE1</td><td></td><td></td></tr>
    <tr><td>99</td><td>VSS</td><td>GND</td><td>-</td></tr>
    <tr><td>100</td><td>VDD</td><td>3V3</td><td>-</td></tr>
  </tbody>
</table>


# BOM
<table>
  <thead>
    <tr><th>Category</th><th>Item</th><th>PN</th><th>Cost</th></tr>
  </thead>
  <tbody>
    <tr><td>Interface Board</td><td>Buttons</td><td>TS15-1212-70-BK-160-SCR-D</td><td rowspan="9">$584.03</td></tr>
    <tr><td></td><td>LEDs</td><td>LTST-C171GKT</td></tr>
    <tr><td>Motor Driver Board</td><td>Motor Drivers</td><td>DRV8376SNLGR</td></tr>
    <tr><td rowspan="6">Microcontroller Board</td><td>Microcontroller</td><td>STM32F411VCT6</td></tr>
    <tr><td>LDO Regulator</td><td>TPS7B6933DBVR</td></tr>
    <tr><td>LSE Crystal</td><td>ABS07-32.768KHZ-7-T</td></tr>
    <tr><td>HSE Crystal</td><td>ABM8W-25.0000MHZ-8-D1X-T3</td></tr>
    <tr><td>Boost Regulator</td><td>TPS61288RQQR</td></tr>
    <tr><td>Headers</td><td>-</td></tr>
    <tr><td rowspan="5">Off-the-Shelf</td><td>Motors/Encoders</td><td>4015 BLDC, AS5600</td><td>$116.61</td></tr>
    <tr><td>IMU</td><td>LSM6DS3TR</td><td>$40.72</td></tr>
    <tr><td>Battery/Battery Holder</td><td>7.68275E+11</td><td>$12.99</td></tr>
    <tr><td>Joystick</td><td>PSP 2-Axis</td><td>$7.00</td></tr>
    <tr><td>General Hardware</td><td>-</td><td>$156.02</td></tr>
    <tr><td colspan="2">Total</td><td></td><td>$917.37</td></tr>
  </tbody>
</table>






