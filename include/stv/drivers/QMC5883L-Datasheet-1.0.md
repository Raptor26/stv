3-Axis Magnetic Sensor
QMC5883L

The  QMC5883L  is  a  multi-chip  three-axis  magnetic  sensor.    This
surface  -mount,  small  sized  chip  has  integrated  magnetic  sensors  with
signal  condition  ASIC,  targeted  for  high  precision  applications  such  as
compassing,    navigation  and    gaming  in  drone,    robot,    mobile  and
personal hand-held devices.

The  QMC5883L  is  based  on  our  state-of-the-art,  high  resolution,
magneto-resistive technology licensed from Honeywell AMR technology.
Along with custom-designed 16-bit ADC ASIC, it offers the advantages of
low noise, high accuracy, low power consumption, offset cancellation and
temperature  compensation.  QMC5883L  enables  1°  to  2°   compass
heading accuracy.  The I²C serial bus allows for easy interface.

The QMC5883L is in a 3x3x0.9mm3 surface mount 16-pin land grid

array (LGA) package.

 FEATURES                                                 BENEFIT

 3-Axis Magneto-Resistive Sensors in a 3x3x0.9 mm3

  Small Size for Highly Integrated Products. Signals Have

Land Grid Array Package (LGA), guaranteed
to operate over an extended temperature range of
-40 °C to +85 °C.

Been Digitized And Calibrated.

  16 Bit ADC With Low Noise AMR Sensors Achieves

  Enables 1° To 2° Degree Compass Heading A ccuracy ,

2 Milli-Gauss Field Resolution

Allows for Navigation and LBS Applications

  Wide Magnetic Field Range (±8 Gauss)

  Maximizes Sensor’s Full Dynamic Range and Resolution

  Temperature Compensated Data Output and

  Automatically Maintains Sensor’s Sensitivity Under Wide

Temperature Output

Operating Temperature Range

  I2C Interface with Standard and Fast Modes.

  High-Speed Interfaces for Fast Data Communications.

Maximum 200Hz Data Output Rate

  Wide Range Operation Voltage (2.16V To 3.6V) and

  Compatible with Battery Powered Applications

Low Power Consumption (75A)

  Lead Free Package Construction

  RoHS Compliance

  Software And Algorithm Support Available

  Compassing Heading, Hard Iron, Soft Iron, and Auto

Calibration Libraries Available

QMC5883L

1

INTERNAL SCHEMATIC DIAGRAM

1.1

Internal Schematic Diagram

Figure 1.   Block Diagram

Table 1.  Block Function

Block
AMR Bridge
MUX
PGA
ADC
Signal Conditioning
I2C
NVM
SET/RST Driver
Reference
Clock Gen.
POR
Temperature Sensor

Function
3 axis magnetic sensor
Multiplexer for sensor channels
Programmable gain amplifier for sensor signals
16 bit Analog-to-Digital converter
Digital blocks for magnetic signal calibration and compensation
Interface logic data I/O
Non-Volatile memory for calibrated parameters
Internal driver to initialize magnetic sensor
Voltage/Current reference for internal biasing
Internal oscillator for internal operation
Power on reset
Temperature sensor for internal sensitivity /offset compensation, and
temperature output

2

2

SPECIFICATIONS AND I/O CHARACTERISTICS

2.1   Product Specifications

Table 2.  Specifications (* Tested and specified at 25°C except stated otherwise.)

Typ

Max
3.6
3.6

Unit
V
V

Parameter
Supply Voltage
I/O Voltage

Standby Current

Conditions
VDD
VDDIO
Total Current on VDD and
VDDIO

Min
2.16
1.65

Continuous Mode
Current

Peak Current in
Active State

Sensor Field
Range
Dynamic Output
Field Range
Sensitivity  [1]

ODR = 10Hz

ODR = 50Hz

Low/Hig
h Power
Mode
(OSR=6
4 or 512)

ODR = 100Hz
ODR = 200Hz
Peak Current on VDD and
VDDIO During
Measurement

Full Scale

Programmable with 2
options
Field Range = ±2G
Field Range = ±8G

Field Range = ±2G

All Ranges
Cross field = 1 Gauss,
Happlied = ±2 Gauss

Linearity
(Best fit linear
curve)
Hysteresis
Cross Axis
Sensitivity
Offset
Sensitivity
Tempco
Temperature
Sensor Sensitivity
Digital Resolution  Change with Gain

Ta = -40℃~85℃

Ta = -40℃~85℃

Field Resolution

Output Data Rate

Standard deviation 100
Data, FS ±2G

Programmable.
10Hz/50Hz/100Hz/200Hz

-8

±2

0.1

10

3

75/100

150/250

250/450
450/850

2.6

12000
3000

0.1

0.3

0.1

±10

±0.05

100

2

X-Y-Z
Orthogonality
Operating
Temperature

ESD

Sensitivity Directions

90±1

HB  Model
Charge Device  Model

-40

2000
750

Note [1]: Sensitivity is calibrated at zero field, it is slightly decreased at high fields.

+8

±8

μA

μA

μA

μA
μA

mA

Gauss

Gauss

LSB/G
LSB/G

%FS

%FS

%/G

mG

%/℃

LSB/℃

1.0

mGauss

200

85

mGauss

Samples
/sec

degree

℃

V

                                                                                                                                              3

QMC5883L

2.2   Absolute Maximum Ratings

Table 3.  Absolute Maximum Ratings (Tested at 25°C except stated otherwise.)

Parameter
VDDIO
VDD
Storage Temperature
Exposed to Magnetic Field (all directions)
Reflow Classification

MIN.
-0.3
-0.3
-40

MAX.
5.4
5.4
125
50000

Units
V
V
℃
Gauss

MSL 3, 260 C Peak Temperature

2.3

I/O Characteristics

Table 4.  I/O Characteristics

Parameter
Voltage Input
High Level 1
Voltage Input
Low Level 1
Voltage Output
High Level
Voltage Output
Low Level

Symbol
VIH1

Pin
SDA, SCL

Condition

VIL1

VOH

VOL

SDA, SCL

INT

INT, SDA

Output Current
≥-100uA
Output Current
≤100uA(INT)
Output Current
≤1mA (SDA)

Min.
0.7*VD
DIO
-0.3

0.8*VD
DIO

TYP.  Max.

VDDIO+
0.3
0.3*VD
DIO

0.2*VD
DIO

Unit
V

V

V

V

3

PACKAGE PIN CONFIGURATIONS

3.1  Package 3-D View

Arrow  indicates  direction  of  magnetic  field  that  generates  a  positive  output  reading  in  normal  measurement
configuration.

<QMC5883L>

Figure 2.  Package 3-D View

4

Table 5.  Pin Configurations

PIN
No.
1
2
3
4
5
6
7
8
9
10
11
12
13
14

15

16

PIN
NAME
SCL
VDD
NC
S1
NC
NC
NC
SETP
GND
C1
GND
SETC
VDDIO
NC

DRDY

SDA

Function

Serial Clock – I2C Master/Slave Clock
Power Supply (2.16V to 3.6V)
Not to be Connected
Tie to VDDIO
Not to be Connected
Not to be Connected
Not to be Connected
Set/Reset Strap Positive – S/R Capacitor (C2) Connection
Supply Ground
Reservoir Capacitor (C1) Connection
Supply Ground
S/R Capacitor (C2) Connection – Driver Side
IO Power Supply (1.71V to VDD)
Not to be Connected
Data  Ready,  Interrupt  Pin.  Default  low.  Data  ready  high  until  data
register  is read.
Serial Data – I2C Master/Slave Data

TOP VIEW ( looking through )

3.2  Package Outlines

3.2.1   Package Type

LGA (Land Grid Array)

3.2.2   Package Size:

3mm (Length)*3mm (Width)*0.9mm (Height)

                                                                                                                                              5

QMC5883L

Figure 3.  Package Size

3.2.3   Marking:

Tracking code:

Text1: D  Fixed code, X  System generated for Customer type 9th bit
Text2: System generated for front 2 of Customer Batch number

Figure 4.  Chip Marking

6

4

EXTERNAL CONNECTION

4.1   Dual Supply Connection

2.16V to 3.6V

1.71V to VDD

Figure 5.   Dual Supply Connection

4.2   Single Supply connection

2.16V to 3.6V

Figure 6.  Single Supply Connection

                                                                                                                                              7

QMC5883L

4.3   Mounting Considerations

The following is the recommend printed circuit board  (PCB) footprint for the QMC5883L. Due to the fine pitch of
the pads, the footprint should be properly centered in the PCB.

0.325

0.5

0.25

0.075

0.625

Figure 7.  QMC5883L PCB footprint

4.4   Layout Considerations

Besides keeping all components that may contain ferrous materials (nickel, etc.) away from the sensor on both
sides of the PCB, it is also recommended that there is no conducting copper line under/near the sensor in any of
the PCB layers.

4.4.1   Solder Paste

A 4 mil stencil and 100% paste coverage is recommended for the electrical contact pads.

4.4.2   Reflow Assembly

This  device  is  classified  as  MSL  3  with  260C  peak  reflow  temperature.  As  specified  by  JEDEC,  parts  with  an
MSL 3 rating require baking prior to soldering, if the part is not kept in a continuously dry (< 10% RH) environment
before assembly.  Reference IPC/JEDEC standard J-STD-033 for additional information.

No  special  reflow  profile  is  required  for  QMC5883L,  which  is  compatible  with  lead  eutectic  and  lead-free  solder
paste  reflow  profiles.  We   recommends  adopting  solder  paste  manufacturer’s  guidelines.  Hand  soldering  is  not
recommended.

4.4.3   External Capacitors

The  external  capacitors  C1  should  be  ceramic  type  with  low  ESR  characteristics.  The  exact  ESR  value  is  not
critical,  but  values  less  than  200  milli-ohms  are  recommended.  Reservoir  capacitor  C1  is  nominally  4.7  µF  in
capacitance. Low ESR characteristics may not be in many small SMT ceramic capacitors (0402), so be prepared
to up-size the capacitors to gain low ESR characteristics.

8

5

BASIC DEVICE OPERATION

5.1   Anisotropic Magneto-Resistive Sensors

The  QMC5883L  magneto-resistive  sensor  circuit  consists  of  tri-axial  sensors  and  application  specific  support
circuits  to  measure magnetic  fields. With  a  DC  power  supply  is  applied  to  the  sensor  two  terminals,  the  sensor
converts any incident magnetic field in the sensitive axis directions to a differential voltage output. The ASIC then
amplifies and processes the signal to have a digital output.

The device has an offset cancellation function to eliminate sensor and ASIC offsets. It also applies a self-aligned
magnetic  field  to  restore  magnetic  state  before  each  measurement  to  ensure  high  accuracy.  Because  of  these
features, the QMC5883L doesn’t need to calibrate every time in most of application situations. It may need to  be
calibrated once in a new system or a system changes a new battery.

5.2   Power Management

There  are  two  power  supply  pins  to  the  device.  VDD  provides  power  for  all  the  internal  analog  and  digital
functional blocks. VDDIO provides power for digital I/O and logic. It is possible to work with VDDIO equal to VDD,
the single supply mode, or with VDDIO lower than VDD, the dual supply mode.

The  device  should  turn-on  both  power  pins  in  order  to  operate  properly.  When  the  device  is  powered  on,  all
registers are reset by POR, then the device transits to the standby mode and waits for further commends.

Table  6  provides  references  for  four  power  states.  Transitions  between  power  state  2  and  power  state  3  are
prohibited, due to leakage current concerns.

Table 6:  Power States

Power State
1
2

VDD
0V
0V

VDDIO
0V
1.65v~3.6v

3
4

2.16v~3.6v
2.16v~3.6v

0
1.65v~3.6v

Power State description
Device Off, No Power Consumption
Device  Off,  Unpredictable  Leakage  Current  on  VDD
due to Floating Node.
Device Off, Same Current as Standby Mode
Device On, Normal Operation Mode, Enters Standby
Mode after POR

5.3   Power On/Off Time

After the device is powered on, some time periods are required for the device fully functional. The external power
supply  requires  a  time  period  for  voltage  to  ramp  up  (PSUP),  it  is  typically  50  milli-second.    However  it  isn’t
controlled  by  the  device.  The  Power  –On  –Reset  time  period  (PORT)  includes  time  to  reset  all  the  logics,  load
values in NVM to proper registers, enter the standby mode and get ready for analogy measurements. The power
on/off time related to the device is in Table 7.

Table 7. Time Required for Power On/Off

Parameter
POR
Completion
Time

Power off
Voltage
Power on
Interval

Symbol  Condition
PORT

Time Period After VDD and
VDDIO at Operating Voltage
to Ready for  I2C Commend
and Analogy Measurement.
Voltage that Device Considers
to be Power Down.
Time Period Required for
Voltage Lower Than SDV to
Enable Next POR

SDV

PINT

Min.

Typ.

Max.
350

Unit
uS

100

0.2

V

uS

                                                                                                                                              9

QMC5883L

Figure 8.  Power On/Off Timing

5.4   Communication Bus Interface I2C and Its Addresses

This  device  will  be  connected  to  a  serial  interface  bus  as  a  slave  device  under  the  control  of  a  master  device,
such as the processor. Control of this device is carried out via I²C.

This device is compliant with I²C  -Bus Specification, document number:  9398 393 40011.  As an I²C compatible
device, this device has a 7-bit serial address and supports I²C protocols.  This device supports standard and fast
speed  modes,  100kHz  and  400kHz,  respectively.  External  pull-up  resistors  are  required  to  support  all  these
modes.

The default  I2C address is 0D: 0001101
If other I2C address options are required, please contact factory..

5.5

Internal Clock

The  device  has  an  internal  clock  for  internal  digital  logic  functions  and  timing  management.  This  clock  is  not
available to external usage.

5.6   Temperature Compensation

Temperature compensation of the measured magnetic data is enabled by default at the factory. Temperature
measured by the built-in temperature sensor will be used to compensate the magnetic sensor’s sensitivity
changes due to temperatures. The compensated magnetic sensor data is placed in the Output Data Registers
automatically.

5.7   Temperature Output

QMC5883L has a built-in temperature sensor, it can provide temperature reading for other applications. The
output is placed in Temperature Output Registers (07H and 08H). The temperature is calibrated for its sensitivity.

10

6   MODES OF OPERATION

6.1   Modes Transition

The device has two different operational modes, controlled by register (09H), mode bits. The main purpose of
these modes is for power management. The modes can be transited from one to the other, as shown below,
through I2C commends of changing mode bits. The default mode is Standby.

Soft Reset could be set at any
time and then chip
automatically transits to
standby mode

Soft Reset

POR

The system automatically
transits to standby mode after
power on reset or soft reset.

OTP Load

Standby

Mode
Change?

YES

Continuous Mode

YES

Mode
Change?

NO

NO

Figure 9.  Modes Transition

6.2  Description of Modes

6.2.1   Continuous-Measurement Mode

During the continuous-measurement mode (mode bits= 01), the magnetic sensor continuously makes
measurements and places measured data in data output registers.  The field range (or sensitivity) and data output
rate registers are also located in the control register (09H), they should be set up properly for your applications in
the continuous-measurement mode.

For example, if the application requires output date rate 50Hz, the ODR bit in control register (09H) should be 01.
If the field range is +/-8 Gauss, the RNG =01.
The over sample rate is optional for you to use.  The default is OSR=00, if your application has enough resolution
and need low power consumption, you may reduce OSR to a lower number, such as OSR=10 (128) or OSR =11
(64).

In the continuous-measurement mode, the magnetic sensor data are automatically compensated for offset and
temperature effects. The gains are calibrated in the factory.

6.2.1.1  Normal Read Sequence

Complete magnetometer data read-out can be done as follow steps.
  Check DRDY pin or by polling DRDY bit in Register 06H
  Read DRDY bit in Register 06H (if polling, it’s unnecessary)

                                                                                                                                              11

QMC5883L

  DRDY: Data ready (“1”) or Not (“0”).
  DOR: Any data has been missed (“1”) or not (“0”)

  Read measured data, if any of the six data register is accessed, DRDY and DOR turn to “0”.
  Data protection, if any of the six data register is accessed, data protection starts. During Data protection

period, data register cannot be updated until the last bits 05H (ZOUT [15:8]) have been read.

Figure 10.  Normal Read Sequence

6.2.1.2  Data Read Sequence Occurs at Measurement

During  measurement,  it’s  possible  to  read  data  register  which  keep  the  previous measured  data.  Therefore,  no
interrupt (DRDY bit) will be set if data reading occurs at the middle of measurement.

Figure 11 Data Read Sequence at Measurement

6.2.1.3  Data Not Read

If  Nth  data  is  skipped,  the  current  data  will  be  flushed  by  next  coming  data.  In  this  case,  interrupt  (DRDY  bit)
keeps high until data is read. DOR bit is set to “1” which indicates a set of measurement data has been lost. DOR
bit turns to “0” once 06H is accessed in next data read operation

Figure 12.  Sequence When Data Not Read

12

6.2.1.4  Data Locks Until Next Measurement Ends

Data lock is activated once any of the data register is accessed. If 05H (data unlock) is not accessed until next
measurements ends, current data blocks next data to update data register. In this case, DOR bit is also set to “1”
until 06H is accessed in next data read.

Figure 13. Sequence When Data Locks

6.2.1.5  Interrupt

An interrupt is generated on DRDY pin each time that magnetic field is measured. The interrupt can be disabled
by set 0AH[0] = 1.

6.2.2   Standby Mode

Standby mode is the default state of QMC5883L upon POR and soft reset, only few function blocks are activated
in this mode, which keeps power consumption as low as possible. In this state, register values are hold on by an
ultra-low power LDO, I2C interface can be woken up by reading or writing any registers. There is no
magnetometer measurement in the Standby mode. Internal clocking is also halted.

7

Application Examples

7.1  Continuous Mode Setup Example

  Write Register 0BH by 0x01 (Define Set/Reset period)
  Write  Register  09H  by  0x1D  (Define  OSR  =  512,  Full  Scale  Range  =  8  Gauss,  ODR  =  200Hz,  set  continuous
measurement mode)

7.2  Measurement Example

  Check status register 06H[0] ,”1” means ready.
  Read data register 00H ~ 05H.

7.3   Standby Example

  Write Register 09H by 0x00

7.4   Soft Reset Example

  Write Register 0AH by 0x80

                                                                                                                                              13

QMC5883L

8

I2C COMMUNICATION PROTOCOL

8.1

I2C Timings

Below table and graph describe the I2C communication protocol times

Table 9.  I2C Timings
Parameter
SCL Clock
SCL Low Period
SCL High Period

SDA Setup Time
SDA Hold Time
Start Hold Time
Start Setup Time
Stop Setup Time
New Transmission
Time
Rise Time
Fall Time

Symbol

Condition  Min.

Typ.

0
1
1

0.1
0
0.6
0.6
0.6
1.3

Max.
400

Unit
kHz
μS

0.9

μS
μS

μS
μS

μS
μS

μS

μS

μS

Figure 14.  I2C Timing Diagram

8.2

I2C R/W Operation

8.2.1   Abbreviation

Table 10.  Abbreviation

SACK
MACK
NACK
RW

Acknowledged by slave
Acknowledged by master
Not acknowledged by master
Read/Write

8.2.2   Start/Stop/Ack

START: Data transmission begins with a high to transition on SDA while SCL is held high. Once I2C transmission
starts, the bus is considered busy.
STOP:  STOP condition is a low to high transition on SDA line while SCL is held high.
ACK: Each byte of data transferred must be acknowledged. The transmitter must release the SDA line during the
acknowledge pulse while the receiver mush then pull the SDA line low so that it remains stable low during the
high period of the acknowledge clock cycle.
NACK: If the receiver doesn’t pull down the SDA line during the high period of the acknowledge clock cycle, it’s
recognized as NACK by the transmitter.

14

8.2.3

I2C Write
I2C write sequence begins with start condition generated by master followed by 7 bits slave address and a write
bit (R/W=0). The slave sends an acknowledge bit (ACK=0) and releases the bus. The master sends the one byte
register address. The slave again acknowledges the transmission and waits for 8 bits data which shall be written
to the specified register address. After the slave acknowledges the data byte, the master generates a stop signal
and terminates the writing protocol.

Table 11.   I2C Write
Slave Address

0  0  0  1  1  0  1  0

R
W  S
A
C
K

Register Address
(0x09)
0  0  0  0  1  0  0  1

S
A
C
K

Data
(0x01)
0  0  0  0  0  0  0  1

S
A
C
K

S
T
O
P

8.2.4

I2C Read
I2C write sequence consists of a one-byte I2C write phase followed by the I2C read phase. A start condition must
be generated between two phase. The I2C write phase addresses the slave and sends the register address to be
read. After slave acknowledges the transmission, the master generates again a start condition and sends the
slave address together with a read bit (R/W=1). Then master releases the bus and waits for the data bytes to be
read out from slave. After each data byte the master has to generate an acknowledge bit (ACK = 0) to enable
further data transfer. A NACK from the master stops the data being transferred from the slave. The slave releases
the bus so that the master can generate a STOP condition and terminate the transmission.
The register address is automatically incremented and more than one byte can be sequentially read out. Once a
new data read transmission starts, the start address will be set to the register address specified in the current I2C
write command.

Table 12.  I2C Read
Slave Address

0  0  0  1  1  0  1  0

Slave Address

0  0  0  1  1  0  1  1

R
W  S
A
C
K

R
W  S
A
C
K

Register Address
(0x00)
0  0  0  0  0  0  0  0

Data
(0x00)
0  0  0  0  0  0  0  0

Data
(0x02)
0  0  0  0  0  0  1  0

M
A
C
K

…………………………
…….
…………………………
…….

S
A
C
K

M
A
C
K

M
A
C
K

Data
(0x01)
0  0  0  0  0  0  0  1

Data
(0x07)
0  0  0  0  0  1  1  1

N
A
C
K

S
T
O
P

S
T
A
R
T

S
T
A
R
T

S
T
A
R
T

M
A
C
K

8.2.5

I2C Pointer Roll-over
QMC5883L has an embedded I2C pointer roll-over function which can improve the data transmission efficiency.
The I2C data pointer will automatically roll between 00H ~ 06H if I2C read begins at any position among 00H~06H.
This function is enabled by set 0AH[6] = 01H.

                                                                                                                                              15

QMC5883L

9

REGISTERS

9.1   Register Map

The table below provides a list of the 8-bit registers embedded in the device and their respective function and
addresses

Table 13. Register Map

Addr.
00H
01H
02H
03H
04H
05H
06H
07H
08H
09H
0AH

0BH
0CH
0DH

6

4

7
3
5
Data Output X LSB Register   XOUT[7:0]
Data Output X MSB Register   XOUT[15:8]
Data Output Y LSB Register YOUT[7:0]
Data Output Y MSB Register YOUT[15:8]
Data Output Z LSB Register ZOUT[7:0]
Data Output Z MSB Register ZOUT[15:8]

TOUT[7:0]
TOUT[15:8]
OSR[1:0]
SOFT_
RST

ROL_P
NT

RNG[1:0]

SET/RESET Period FBR [7:0]
Reserved
Chip ID

1

0

2

Access
Read only
Read only
Read only
Read only
Read only
Read only
DOR  OVL  DRDY  Read only
Read only
Read only
Read/Write
R/W, Read
only on
blanks
Read/Write
Read only
Read only

INT_E
NB

MODE[1:0]

ODR[1:0]

9.2   Register Definition

9.2.1 Output Data Register

Registers 00H ~ 05H store the measurement data from each axis magnetic sensor in continuous-measurement.
In the continuous measurement mode, the output data is refreshed periodically based on the data update rate
ODR setup in control registers 1. The data stays the same, regardless of reading status through I2C, until new
data replaces them.  Each axis has 16 bit data width in 2’s complement, i.e., MSB of 01H/03H/05H indicates the
sign of each axis. The output data of each channel saturates at -32768 and 32767.

6

4

Table 14.  Output Data Register
Addr.
00H
01H
02H
03H
04H
05H

7
3
5
Data Output X LSB Register   XOUT[7:0]
Data Output X MSB Register  XOUT[15:8]
Data Output Y LSB Register   YOUT[7:0]
Data Output Y MSB Register  YOUT[15:8]
Data Output Z LSB Register   ZOUT[7:0]
Data Output Z MSB Register  ZOUT[15:8]

2

1

0

9.2.2 Status Register

There are two status registers located in address 06H and 0CH.
Register 06H has three bits indicating for status flags, the rest are reserved for factory use. The status registers
are read only bits.

Table 15.  Status Register 1

Addr.

7

6

5

4

3

2

1

0

16

06H

DOR

OVL

DRDY

Data Ready Register (DRDY), it is set when all three axis data is ready, and loaded to the output data registers in
the continuous measurement mode. It is reset to “0” by reading any data register (00H~05H) through I2C
commends

DRDY: “0”: no new data, “1”: new data is ready

Overflow flag (OVL) is set to “1” if any data of three axis magnetic sensor channels is out of range. The output
data of each axis saturates at -32768 and 32767,  if any of the axis exceeds this range, OVL flag is set to “1”. This
flag is reset to “0” if next measurement goes back to the range of (-32768, 32767), otherwise, it keeps as “1”.

OVL: “0”: normal, “1”: data overflow

Data Skip (DOR) bit is set to “1” if all the channels of output data registers are skipped in reading in the
continuous-measurement mode. It is reset to “0” by reading any data register (00H~05H) through I2C

DOR:

“0”: normal, “1”: data skipped for reading

9.2.3 Temperature Data Registers

Registers 07H-08H store temperature sensor output data. 16 bits temperature sensor output is in 2’s complement.
Temperature sensor gain is factory-calibrated, but its offset has not been compensated, only relative temperature
value is accurate. The temperature coefficient is about 100 LSB/℃

Table 17. Temperature Sensor Output

5

4

3

2

1

0

Addr.
07H
08H

7
6
TOUT[7:0]
TOUT[15:8]

9.2.4 Control Registers

Two 8-bits registers are used to control the device configurations.
Control register 1 is located in address 09H, it sets the operational modes (MODE). output data update rate
(ODR), magnetic field measurement range or sensitivity of the sensors (RNG) and over sampling rate (OSR).
Control register 2 is located in address 0AH. It controls Interrupt Pin enabling (INT_ENB), Point roll over function
enabling(POL_PNT) and soft reset (SOFT_RST).

Two bits of MODE registers can transfer mode of operations in the device, the two modes are Standby, and
Continuous measurements. The default mode after Power-on-Reset (POR) is standby. There is no any restriction
in the transferring between the modes.

Output  data  rate  is  controlled  by  ODR  registers.  Four  data  update  frequencies  can  be  selected:  10Hz,  50Hz,
100Hz and 200Hz. For most of compassing applications, we recommend 10 Hz for low power consumption. For
gaming, the high update rate such as 100Hz or 200Hz can be used.

Field  ranges  of  the  magnetic  sensor  can  be  selected  through  the  register  RNG.  The  full  scale  field  range  is
determined by the application environments. For magnetic clear environment, low field range such as +/- 2gauss
can be used. The field range goes hand in hand with the sensitivity of the magnetic sensor. The lowest field range
has the highest sensitivity, therefore, higher resolution.
Over  sample  Rate  (OSR)  registers  are  used  to  control  bandwidth  of  an  internal  digital  filter.  Larger  OSR  value
leads to smaller filter bandwidth, less in-band noise and higher power consumption.  It could be used to reach a
good balance between noise and power. Four over sample ratio can be selected, 64, 128, 256 or 512.

                                                                                                                                              17

QMC5883L

Table 18.  Control Register 1

Addr
09H

Reg.
Mode
ODR
RNG
OSR

7

6

5

4

3

2

1

OSR[1:0]

RNG[1:0]

ODR[1:0]

0
MODE[1:0]

Definition
Mode Control
Output Data Rate
Full Scale
Over
Ratio

Sample

00
Standby
10Hz
2G
512

01
Continuous
50Hz
8G
256

11

10
Reserve  Reserve
100Hz
Reserve  Reserve
128

200Hz

64

Interrupt enabling is controlled by register INT_ENB in control register 2. Once the interrupt is enabled, it will flag
when new data is in Data Output Registers.
INT_ENB:  “0”: enable interrupt PIN,  “1”: disable interrupt PIN

Pointer roll-over function is controlled by ROL_PNT register. When the point roll-over function is enabled, the I2C
data pointer automatically rolls between 00H ~ 06H, if I2C read begins at any address among 00H~06H.

ROL_PNT: “0”: Normal,  “1”: Enable pointer roll-over function

Soft Reset can be done by changing the register SOFT_RST to set. Soft reset can be invoked at any time of any
mode. For example, if soft reset occurs at the middle of continuous mode reading, QMC5883L immediately
switches to standby mode due to mode register is reset to “00” in default.

SOFT_RST: “0”: Normal “1”: Soft reset, restore default value of all registers.

Table 19.  Control Register 2
7
Addr.
SOFT_R
0AH
ST

6
ROL_PN
T

9.2.5 SET/RESET Period Register

5

4

3

2

1

0
INT_ENB

SET/RESET Period is controlled by FBR [7:0]. It is recommended that the register 0BH is written by 0x01.

Table 20. SET/RESET Period Register
Addr.
5
0BH

7
SET/RESET Period FBR [7:0]

6

4

3

2

1

0

9.2.6 Chip ID Register

This register is chip identification register. It returns 0xFF.

Table 21. Chip ID Register
6
7
Addr.
1
1
0DH

5
1

4
1

3
1

2
1

1
1

0
1

18

ORDERING INFORMATION

Ordering Number

Temperature Range

Package

Packaging

QMC5883L-TR

-40℃~85℃

LGA-16

Tape and Reel: 3k pieces/reel

vership@foxmail.com

.

-

.

                                                                                                                                              19


