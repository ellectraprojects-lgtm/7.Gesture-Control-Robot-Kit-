# Gesture Control Robot Kit

## 1. Project Overview

The **Gesture Control Robot** is a wireless-free, touchless robot that can be controlled using hand gestures.

The **APDS-9960 gesture sensor** detects hand movements such as:

- UP
- DOWN
- LEFT
- RIGHT

The **Arduino Nano** processes the detected gesture and controls the two DC gear motors through the **L298N motor driver**.

This project demonstrates the basic concepts of:

- Gesture sensing
- I2C communication
- Motor control
- Embedded programming
- Battery-powered robotics
- Human-machine interaction

## 2. Main Features

- Touchless hand gesture control
- Forward movement
- Backward movement
- Left turning
- Right turning
- Stop command
- Two-wheel drive
- Rechargeable/battery-powered operation
- Simple Arduino-based control system

## 3. Components Required

| Component | Quantity |
|---|---:|
| 5V Power Adapter DC 5V 2A | 1 |
| 5V Power Module DC-DC | 1 |
| 1K/10K Resistors | 5 |
| Jumper Wires | 1 set |
| DC Gear Motor BO | 2 |
| 18650 Battery 3.7V | 3 |
| Red LED 5mm | 1 |
| Arduino Nano Pre-programmed | 1 |
| Buzzer 5V | 1 |
| L298N Motor Driver Module | 1 |
| APDS-9960 Gesture Sensor | 1 |
| Breadboard | 1 |
| 3 Cell 18650 Holder | 1 |
| Power Switch ON/OFF | 1 |
| Red Chassis | 1 |

**Approximate component value: ₹1,993**

## 4. How It Works

The APDS-9960 detects the movement of a hand using infrared-based gesture sensing. The sensor communicates with the Arduino through the I2C interface.

The Arduino receives the gesture and converts it into a motor command.

### Gesture Mapping

| Hand Gesture | Robot Action |
|---|---|
| UP | Move Forward |
| DOWN | Move Backward |
| LEFT | Turn Left |
| RIGHT | Turn Right |
| No Gesture | Stop |

The Arduino sends the appropriate control signals to the L298N motor driver, which drives the left and right DC motors.

## 5. Basic System Flow

```text
        Hand Movement
              ↓
       APDS-9960 Sensor
              ↓
        I2C Communication
              ↓
        Arduino Nano
              ↓
        L298N Driver
          ↙       ↘
    Left Motor   Right Motor
          ↘       ↙
          Robot
```

## 6. Power System

The robot uses three 18650 cells in the battery holder.

Three 3.7V cells provide approximately **11.1V nominal** when connected in series.

The DC-DC power module is used to provide an appropriate regulated supply for low-voltage electronics.

The motor supply and logic supply must be wired correctly according to the selected modules and their voltage ratings.

**Important:** Do not connect the raw 3-cell battery voltage directly to components that require regulated 5V.

## 7. Software

The robot can be programmed using the **Arduino IDE**.

The APDS-9960 requires an appropriate Arduino library for gesture detection. Arduino provides the `Arduino_APDS9960` library, while the SparkFun library is another option for APDS-9960 breakout boards.

Recommended development sequence:

1. Install Arduino IDE.
2. Install the APDS-9960 library.
3. Connect the Arduino Nano.
4. Select the correct board and COM port.
5. Upload the gesture sensor test program.
6. Verify gestures through Serial Monitor.
7. Connect the L298N motor driver.
8. Test each motor independently.
9. Combine gesture detection with motor control.

## 8. Expected Result

After successful programming:

- Move your hand **UP** → Robot moves forward.
- Move your hand **DOWN** → Robot moves backward.
- Move your hand **LEFT** → Robot turns left.
- Move your hand **RIGHT** → Robot turns right.
- When no valid gesture is detected → Robot remains stopped.

## 9. Learning Outcomes

After completing this project, students will understand:

- How gesture sensors work
- How I2C sensors communicate with microcontrollers
- How Arduino reads sensor data
- How an L298N controls DC motors
- How to implement decision-making using `if/else` or `switch` statements
- Basic robot movement control
- Battery and regulated power distribution

## 10. Safety Notes

- Check battery polarity before powering the circuit.
- Use a suitable 18650 holder.
- Do not short-circuit lithium-ion batteries.
- Verify the output voltage of the DC-DC module before connecting electronics.
- Ensure the L298N motor supply and Arduino supply are connected correctly.
- Test the robot with the wheels lifted before the first complete movement test.

## 11. Project Goal

The goal of this project is to build a simple **touchless human-machine interface** where natural hand movements are converted into physical robot movement.

The project can later be extended with:

- Speed control
- Obstacle detection
- Bluetooth control
- OLED display
- Voice control
- Autonomous mode
- Buzzer feedback
- RGB status indication
- Multiple gesture commands