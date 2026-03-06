### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 1 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

# IR Receiver Modules for Remote Control Systems

### LINKS TO ADDITIONAL RESOURCES

### DESCRIPTION

#### This IR receiver series is optimized for long burst remote

#### control systems in different environments. The customer

#### can chose between different IC settings (AGC variants), to

#### find the optimum solution for his application. The higher the

#### AGC, the better noise is suppressed, but the lower the code

#### compatibility.

#### The devices contain a PIN diode and a preamplifier

#### assembled on a lead frame. The epoxy package contains an

#### IR filter. The demodulated output signal can be directly

#### connected to a microprocessor for decoding. These

#### components have not been qualified to automotive

#### specifications.

### FEATURES

- Individual IC settings to reach maximum

#### performance

- Immunity against noise (lamps, LCD TV, Wi-Fi)
- Low supply current
- Photo detector and preamplifier in one package
- Supply voltage: 2.0 V to 5.5 V
- Material categorization:

#### for definitions of compliance please see

#### http://www.vishay.com/doc?

### APPLICATIONS

- Infrared remote control systems

### DESIGN SUPPORT TOOLS

- 3D models
- Window size calculator

### BLOCK DIAGRAM

```
Product Page Marking Packages Holders Bends and Cuts
```
```
30 kΩ
```
```
GND
```
```
VS
```
```
OUT
Demo-
Input AGC pass
```
```
PIN
```
```
Band
dulator
```
```
Control circuit
```
```
16833-
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 2 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

### MECHANICAL DATA

#### Pinning for TSOP44.., TSOP48..:

#### 1 = OUT, 2 = GND, 3 = VS

#### Pinning for TSOP22.., TSOP24..:

#### 1 = OUT, 2 = VS, 3 = GND

### ORDERING CODE

#### TSOP2..., TSOP4... - 2160 pieces in tubes

### APPLICATION CIRCUIT

Note

- Stresses beyond those listed under “Absolute Maximum Ratings” may cause permanent damage to the device. This is a stress rating only
    and functional operation of the device at these or any other conditions beyond those indicated in the operational sections of this specification
    is not implied. Exposure to absolute maximum rating conditions for extended periods may affect the device reliability

```
23198
```
```
1
2
3
```
##### C 1

```
IR receiver
```
##### GND

```
Circuit
```
```
μC
```
##### R 1

##### + VS

##### GND

```
Transmitter
with
TSALxxxx
```
##### VS

##### VO

```
17170-
```
##### OUT

```
R 1 and C 1 recommended in case there are strong ripple or
spikes on the supply line.
```
### PARTS TABLE

##### AGC LEGACY, FOR

##### LONG BURST REMOTE CONTROLS (AGC2)

##### RECOMMENDED FOR

##### LONG BURST CODES (AGC4)

```
Carrier
frequency
```
```
30 kHz TSOP4830 TSOP2230 TSOP4430 TSOP
33 kHz TSOP4833 TSOP2233 TSOP4433 TSOP
36 kHz TSOP4836 TSOP2236 TSOP4436 (1)(2)(3) TSOP2436 (1)(2)(3)
38 kHz TSOP4838 TSOP2238 TSOP4438 (4)(5)(6)(9)(10) TSOP2438 (4)(5)(6)(9)(10)
40 kHz TSOP4840 (8) TSOP2240 (8) TSOP4440 TSOP
56 kHz TSOP4856 (11) TSOP2256 (11) TSOP4456 (6)(7) TSOP2456 (6)(7)
Package Mold
Pinning 1 = OUT, 2 = GND, 3 = VS 1 = OUT, 2 = VS, 3 = GND 1 = OUT, 2 = GND, 3 = VS 1 = OUT, 2 = VS, 3 = GND
Dimensions (mm) 6.0 W x 6.95 H x 5.6 D
Mounting Leaded
Application Remote control
```
```
Best choice for
```
```
(1) RC-5 (2) RC-6 (3) Panasonic (4) NEC (5) Sharp (6) r-step (7) Thomson RCA
(8) Sony (9) Mitsubishi (10) Sejin 4PPM (11) Cisco
```
```
Special options
```
- Narrow optical filter: [http://www.vishay.com/doc?](http://www.vishay.com/doc?)
- Wide optical filter: [http://www.vishay.com/doc?](http://www.vishay.com/doc?)

### ABSOLUTE MAXIMUM RATINGS

##### PARAMETER TEST CONDITION SYMBOL VALUE UNIT

```
Supply voltage VS -0.3 to +6 V
Supply current IS 5mA
Output voltage VO -0.3 to 5.5 V
Voltage at output to supply VS - VO -0.3 to (VS + 0.3) V
Output current IO 5mA
Junction temperature Tj 100 °C
Storage temperature range Tstg -25 to +85 °C
Operating temperature range Tamb -25 to +85 °C
Power consumption Tamb ≤ 85 °C Ptot 10 mW
Soldering temperature t ≤ 10 s, 1 mm from case Tsd 260 °C
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 3 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

### TYPICAL CHARACTERISTICS (Tamb = 25 °C, unless otherwise specified)

```
Fig. 1 - Output Active Low
```
```
Fig. 2 - Pulse Length and Sensitivity in Dark Ambient
```
```
Fig. 3 - Output Function
```
```
Fig. 4 - Output Pulse Diagram
```
### ELECTRICAL AND OPTICAL CHARACTERISTICS (Tamb = 25 °C, unless otherwise specified)

##### PARAMETER TEST CONDITION SYMBOL MIN. TYP. MAX. UNIT

```
Supply current
```
```
Ev = 0, VS = 3.3 V ISD 0.25 0.35 0.45 mA
Ev = 40 klx, sunlight ISH -0.45- mA
Supply voltage VS 2.0 - 5.5 V
```
```
Transmission distance
```
```
Ev = 0, test signal see Fig. 1,
IR diode TSAL6200,
IF = 50 mA
```
```
d-24-m
```
```
Output voltage low IOSL = 0.5 mA, Ee = 0.7 mW/m
```
(^2) ,
test signal see Fig. 1
VOSL - - 100 mV
Minimum irradiance
Test signal: RC5 code Ee min. - 0.12 0.25 mW/m^2
Test signal: NEC code Ee min. - 0.16 0.35 mW/m^2
Maximum irradiance
tpi - 4/fo < tpo < tpi + 4/fo,
test signal see Fig. 1 Ee max.^30 - - W/m
2
Directivity Angle of half transmission
distance
φ1/2 -± 45- deg
Ee
T
tpi (1)
t
VO
VOH
VOL
t
Optical Test Signal
(IR diode TSAL6200, 30 pulses, f = f 0 , T = 10 ms)
Output Signal
td (2) tpo (3)
(2) 7/f
0 < td < 13/f 0
(3) t
pi - 4/f 0 < tpo < tpi + 4/f 0
16110-
(1) t
pi ≥ 10/f 0
10
100
1000
10000
0
0.
0.
0.
0.
0.
0.
0.
0.
0.
1.
0.1 10 1000 100 000
Axis Title
2nd line 1st line2nd line
tpo

- Output Pulse Width (ms)

```
Ee- Irradiance (mW/m^2 )
```
```
Output pulse width
```
```
Input burst length
```
```
λ = 950 nm,
optical test signal, Fig. 1
```
```
Ee
```
```
t
```
##### VO

##### VOH

##### VOL

```
t
```
```
600 μs 600 μs
```
```
t = 60 ms
```
```
ton toff
```
```
94 8134
```
```
Optical Test Signal
```
```
Output Signal , (see Fig. 4)
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.1 1 10 100 1000 10 000
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
ton
```
```
, t
```
```
off
```
- Output Pulse Width (ms)

```
Ee- Irradiance (mW/m^2 )
```
```
ton
```
```
toff
```
```
λ= 950nm,
optical test signal, Fig. 3
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 4 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

```
Fig. 5 - Frequency Dependence of Responsivity
```
```
Fig. 6 - Sensitivity in Bright Ambient
```
```
Fig. 7 - Sensitivity vs. Supply Voltage Disturbances
```
```
Fig. 8 - Max. Envelope Duty Cycle vs. Burst Length
```
```
Fig. 9 - Sensitivity vs. Ambient Temperature
```
```
Fig. 10 - Relative Spectral Sensitivity vs. Wavelength
```
```
16925
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
1.
```
```
1.
```
```
0.7 0.8 1.0 1.1 1.2 1.
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
Ee min.
```
```
/E
```
- Relative Responsivitye

```
f = f 0 ± 5 %
Δf(3 dB) = f 0 /
```
```
0.
f/f 0 - Relative Frequency
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
1
```
```
2
```
```
0.01 0.1 1 10 100
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
E
```
```
e min.
```
- Threshold Irradiance (mW/m

```
2 )
```
```
Ee- Ambient DC Irradiance (W/m^2 )
```
```
Correlation with ambient light sources:
10 W/m^2 = 1.4 klx (std. ilum. A, T = 2855 K)
10 W/m^2 = 8.2 klx (daylight, T = 5900 K)
```
```
Wavelength of ambient
illumination: λ = 950 nm
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
1 10 100 1000
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
E
```
```
e min.
```
- Threshold Irradiance (mW/m

```
2 )
```
```
∆VS RMS- AC Voltage on DC Supply Voltage (mV)
```
```
f = 100 Hz
```
```
f = 10 kHz
```
```
f = 30 kHz
```
```
f = f 0
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
1.
```
```
0 20 40 60 80 100 120 140
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
Maximum Envelope Duty Cycle
```
```
Burst Length (Number of Cycles/Burst)
```
```
AGC 4
```
```
f = 38 kHz, Ee= 2 mW/m^2
```
```
AGC 2
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
-30 -10 10 30 50 70 90
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
E
```
```
e min.
```
- Threshold Irradiance (mW/m

```
2 )
```
```
Tamb- Ambient Temperature (°C)
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
1.
```
```
750 850 950 1050 1150
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
S(
```
```
λ)
```
```
rel.
```
- Relative Spectral Sensitivity

```
23180 λ - Wavelength (nm)
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 5 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

```
Fig. 11 - Horizontal Directivity Fig. 12 - Sensitivity vs. Supply Voltage
```
```
96 12223p
```
```
0.6 0.4 0.2 0
```
```
0.
```
```
0°
30°
```
```
10° 20°
```
```
40°
```
```
50°
```
```
60°
```
```
70°
80°
```
```
1.
```
```
0.
```
```
0.
```
```
drel - Relative Transmission Distance
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
0.
```
```
123456
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
E
```
```
e min.
```
- Threshold Irradiance (mW/m

```
2 )
```
```
VS- Supply Voltage (V)
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 6 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

### SUITABLE DATA FORMAT

#### This series is designed to suppress spurious output pulses

#### due to noise or disturbance signals. The devices can

#### distinguish data signals from noise due to differences in

#### frequency, burst length, and envelope duty cycle. The data

#### signal should be close to the device’s band-pass center

#### frequency (e.g. 38 kHz) and fulfill the conditions in the table

#### below.

#### When a data signal is applied to the product in the

#### presence of a disturbance, the sensitivity of the receiver

#### is automatically reduced by the AGC to insure that no

#### spurious pulses are present at the receiver’s output. Some

#### examples which are suppressed are:

- DC light (e.g. from tungsten bulbs sunlight)
- Continuous signals at any frequency
- Strongly or weakly modulated patterns from fluorescent

#### lamps with electronic ballasts (see Fig. 13 or Fig. 14).

- 2.4 GHz and 5 GHz Wi-Fi

```
Fig. 13 - IR Disturbance from Fluorescent Lamp
With Low Modulation
```
```
Fig. 14 - IR Disturbance from Fluorescent Lamp
With High Modulation
```
Note

- For data formats with short bursts please see the datasheet of TSOP23.., TSOP43..

```
16920
```
```
10
```
```
100
```
```
1000
```
```
10000
```
```
0
```
```
1
```
```
2
```
```
3
```
```
4
```
```
5
```
```
6
```
```
7
```
```
0 5 10 15 20
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
IR Signal Amplitude
```
```
Time (ms)
```
```
16921
```
```
10
```
```
100
```
```
1000
```
```
10000
```
-
-
-

```
0
```
```
20
```
```
40
```
```
0 5 10 15 20
```
```
Axis Title
```
```
2nd line 1st line2nd line
```
```
IR Signal Amplitude
```
```
Time (ms)
```
##### TSOP22.., TSOP48.. TSOP24.., TSOP44..

```
Minimum burst length 10 cycles/burst 10 cycles/burst
After each burst of length
a minimum gap time is required of
```
```
10 to 72 cycles
≥ 10 cycles
```
```
10 to 40 cycles
≥ 10 cycles
For bursts greater than
a minimum gap time in the data stream is needed of
```
```
72 cycles
> 3 x burst length
```
```
40 cycles
> 10 x burst length
Maximum number of continuous short bursts/second 950 1500
NEC code Yes Preferred
RC5/RC6 code Yes Preferred
Thomson RCA 56 kHz code Yes Preferred
Sharp code Yes Preferred
Sony code Preferred No
r-step code Yes Preferred
```
```
Suppression of interference from fluorescent lamps
```
```
Mild disturbance patterns
are suppressed (example:
signal pattern of Fig. 13)
```
```
Complex and critical disturbance patterns
are suppressed (example: signal pattern
of Fig. 14 or highly dimmed LCDs)
```

### http://www.vishay.com

## Vishay Semiconductors

Rev. 2.4, 23-May-2025 7 Document Number: 82459

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

### PACKAGE DIMENSIONS in millimeters

```
Not indicated tolerances ± 0.
```
```
Drawing-No.: 6.550-5169.01-
Issue: 9; 03.11.
13655
```
```
specifications
```
```
according to DIN
```
```
technical drawings
```
```
3.
```
```
0.5 max.
```
```
1.
```
```
4.
```
```
6
```
```
0.85 max.
```
```
0.
```
```
1
```
```
1
```
```
8.
```
```
(5.55)
```
```
6.
```
```
5.
```
```
30.5 ± 0.
```
```
2.54 nom.
```
```
2.54 nom.
0.7 max.
```
```
5.
```
```
marking area
```
```
R 2.
```

# Legal Disclaimer Notice

### http://www.vishay.com

## Vishay

Revision: 01-Jan-2026 1 Document Number: 91000

##### THIS DOCUMENT IS SUBJECT TO CHANGE WITHOUT NOTICE. THE PRODUCTS DESCRIBED HEREIN AND THIS DOCUMENT

# Disclaimer

#### ALL PRODUCT, PRODUCT SPECIFICATIONS AND DATA ARE SUBJECT TO CHANGE WITHOUT NOTICE TO IMPROVE

#### RELIABILITY, FUNCTION OR DESIGN OR OTHERWISE.

#### Vishay Intertechnology, Inc., its affiliates, agents, and employees, and all persons acting on its or their behalf (collectively,

#### “Vishay”), disclaim any and all liability for any errors, inaccuracies or incompleteness contained in any datasheet or in any other

#### disclosure relating to any product.

#### Vishay makes no warranty, representation or guarantee regarding the suitability of the products for any particular purpose or

#### the continuing production of any product. To the maximum extent permitted by applicable law, Vishay disclaims (i) any and all

#### liability arising out of the application or use of any product, (ii) any and all liability, including without limitation special,

#### consequential or incidental damages, and (iii) any and all implied warranties, including warranties of fitness for particular

#### purpose, non-infringement and merchantability.

#### Statements regarding the suitability of products for certain types of applications are based on Vishay's knowledge of typical

#### requirements that are often placed on Vishay products in generic applications. Such statements are not binding statements

#### about the suitability of products for a particular application. It is the customer's responsibility to validate that a particular product

#### with the properties described in the product specification is suitable for use in a particular application. Parameters provided in

#### datasheets and / or specifications may vary in different applications and performance may vary over time. All operating

#### parameters, including typical parameters, must be validated for each customer application by the customer's technical experts.

#### Product specifications do not expand or otherwise modify Vishay's terms and conditions of purchase, including but not limited

#### to the warranty expressed therein.

#### Hyperlinks included in this datasheet may direct users to third-party websites. These links are provided as a convenience and

#### for informational purposes only. Inclusion of these hyperlinks does not constitute an endorsement or an approval by Vishay of

#### any of the products, services or opinions of the corporation, organization or individual associated with the third-party website.

#### Vishay disclaims any and all liability and bears no responsibility for the accuracy, legality or content of the third-party website

#### or for that of subsequent links.

#### Vishay products are not designed for use in life-saving or life-sustaining applications or any application in which the failure of

#### the Vishay product could result in personal injury or death unless specifically qualified in writing by Vishay. Customers using or

#### selling Vishay products not expressly indicated for use in such applications do so at their own risk. Please contact authorized

#### Vishay personnel to obtain written terms and conditions regarding products designed for such applications.

#### No license, express or implied, by estoppel or otherwise, to any intellectual property rights is granted by this document or by

#### any conduct of Vishay. Product names and markings noted herein may be trademarks of their respective owners.

© 2026 VISHAY INTERTECHNOLOGY, INC. ALL RIGHTS RESERVED


