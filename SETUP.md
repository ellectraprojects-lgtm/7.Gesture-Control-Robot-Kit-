# Gesture Control Robot — Setup Guide

## 1. Required Software

Install the following software before starting:

- Arduino IDE
- Arduino Nano board package
- APDS-9960 gesture sensor library
- USB driver for your Arduino Nano, if required

## 2. Install Arduino IDE

Download and install the latest Arduino IDE from the official Arduino website.

Open Arduino IDE after installation.

## 3. Connect Arduino Nano

Connect the Arduino Nano to your computer using a USB cable.

In Arduino IDE:

**Tools → Board → Arduino AVR Boards → Arduino Nano**

Then select:

**Tools → Processor → ATmega328P**

If your Nano is a clone and uploading fails, try:

**ATmega328P (Old Bootloader)**

Select the correct port from:

**Tools → Port**

## 4. Install APDS-9960 Library

Open:

**Sketch → Include Library → Manage Libraries**

Search for:

```text
APDS9960
```

Install the appropriate APDS-9960 library used by your code.

If the project code uses the Arduino library, install:

```text
Arduino_APDS9960
```

If the code uses SparkFun APIs, install the corresponding SparkFun APDS-9960 library instead.

**Important:** The library and the code must match. Do not install multiple libraries with conflicting APDS9960 APIs unless you know which one the sketch is using.

## 5. Install Motor Control Libraries

The L298N motor driver normally does **not** require a dedicated library.

Motor control can be performed directly using Arduino digital/PWM pins.

Typical functions include:

```cpp
digitalWrite();
analogWrite();
```

## 6. Check I2C Communication

The APDS-9960 communicates with the Arduino Nano using I2C.

For a standard Arduino Nano:

| APDS-9960 | Arduino Nano           |
| --------- | ---------------------- |
| VCC       | Suitable sensor supply |
| GND       | GND                    |
| SDA       | A4                     |
| SCL       | A5                     |

Before connecting power, verify the exact APDS-9960 breakout board voltage requirements.

## 7. Configure the Project

Before uploading the final program:

1. Open the project `.ino` file.
2. Check the motor-control pin definitions.
3. Check the APDS-9960 initialization.
4. Check the gesture direction definitions.
5. Verify the selected Arduino Nano processor.
6. Compile the sketch.
7. Fix any missing-library errors.
8. Upload the program.

## 8. First Sensor Test

Do not connect the motors for the first sensor test.

Upload an APDS-9960 test sketch.

Open:

**Tools → Serial Monitor**

Set the baud rate required by the sketch.

Move your hand in front of the sensor and verify that gestures are detected.

Expected output should correspond to commands such as:

```text
UP
DOWN
LEFT
RIGHT
```

If gestures are not detected, check:

- SDA connection
- SCL connection
- VCC connection
- GND connection
- Sensor orientation
- Library installation
- I2C address
- Sensor distance from your hand

## 9. Motor Test

After confirming that the gesture sensor works, connect the L298N.

Test the motors individually before combining them with gesture control.

Verify:

```text
Forward
Backward
Left
Right
Stop
```

If one motor rotates in the opposite direction, reverse the motor's two wires or change the corresponding motor-control logic in the code.

## 10. Power Setup

The kit contains three 18650 cells and a DC-DC power module.

Before connecting the Arduino and sensor:

1. Check the battery holder wiring.
2. Verify battery polarity.
3. Measure the battery voltage.
4. Configure the DC-DC module to the required output voltage.
5. Measure the regulated output using a multimeter.
6. Only then connect the electronics.

### Important

Do **not** assume that the DC-DC module is configured for 5V.

Always measure the output before connecting the Arduino or sensor.

## 11. Final Assembly Procedure

Recommended order:

### Step 1 — Prepare Chassis

Mount:

- DC gear motors
- Wheels
- Battery holder
- Arduino Nano
- L298N motor driver
- APDS-9960 sensor

### Step 2 — Test Power

Verify regulated voltage with a multimeter.

### Step 3 — Test Sensor

Confirm APDS-9960 gesture detection.

### Step 4 — Test Motors

Confirm both motors operate correctly.

### Step 5 — Upload Final Code

Upload the complete gesture-control program.

### Step 6 — Connect Everything

Connect:

```text
APDS-9960
      ↓
Arduino Nano
      ↓
L298N Motor Driver
      ↓
DC Gear Motors
```

### Step 7 — Test Robot

Lift the robot wheels from the ground and test:

- UP → Forward
- DOWN → Backward
- LEFT → Left
- RIGHT → Right
- No command → Stop

## 12. Troubleshooting

### Arduino Nano Not Detected

Check:

- USB cable
- COM port
- USB driver
- Board selection
- Processor selection

Try:

```text
ATmega328P
```

and then:

```text
ATmega328P (Old Bootloader)
```

### APDS-9960 Not Detected

Check:

- SDA → A4
- SCL → A5
- GND
- VCC
- Sensor voltage requirement
- Library
- I2C connections

### Motors Do Not Move

Check:

- Battery voltage
- L298N power connections
- Common GND
- Motor wiring
- Arduino motor-control pins
- L298N enable connections

### Robot Moves in the Wrong Direction

Reverse the motor wires or change the corresponding motor direction logic in the Arduino code.

### Arduino Resets When Motors Start

This commonly indicates a power-supply problem or motor noise.

Check:

- Battery condition
- DC-DC converter capacity
- Common ground
- Motor supply wiring
- Voltage drop during motor startup

Keep the motor power path separate from the regulated logic supply where appropriate, while maintaining a common ground reference.

## 13. Final Checklist

- [ ] Arduino IDE installed
- [ ] Arduino Nano detected
- [ ] Correct board selected
- [ ] Correct processor selected
- [ ] Correct COM port selected
- [ ] APDS-9960 library installed
- [ ] I2C wiring checked
- [ ] Gesture sensor tested
- [ ] L298N wiring checked
- [ ] Both motors tested
- [ ] Battery polarity checked
- [ ] DC-DC output voltage measured
- [ ] Final program uploaded
- [ ] Robot movement tested
