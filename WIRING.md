# Gesture Control Robot — Wiring Guide

## 1. System Wiring Overview

The robot consists of:

```text
APDS-9960 Gesture Sensor
          │
          │ I2C
          ▼
     Arduino Nano
          │
          │ Motor Control
          ▼
     L298N Driver
       │       │
       ▼       ▼
   Motor 1   Motor 2
```

The three 18650 batteries provide the main power source. The DC-DC module is used to provide regulated power for the electronics.

---

# 2. Arduino Nano Pin Assignment

The following pin assignment can be used for the project.

| Arduino Nano Pin | Connected To | Function |
|---|---|---|
| A4 | APDS-9960 SDA | I2C SDA |
| A5 | APDS-9960 SCL | I2C SCL |
| D5 | L298N ENA | Left motor speed/PWM |
| D6 | L298N ENB | Right motor speed/PWM |
| D7 | L298N IN1 | Left motor direction |
| D8 | L298N IN2 | Left motor direction |
| D9 | L298N IN3 | Right motor direction |
| D10 | L298N IN4 | Right motor direction |
| D13 | Red LED | Status indication |
| D4 | Buzzer | Buzzer control |
| 5V | Regulated 5V rail | Logic supply |
| GND | Common GND | Ground |

> **Note:** These are proposed software pin assignments. The final Arduino code must use the same pin numbers.

---

# 3. APDS-9960 Gesture Sensor Wiring

The APDS-9960 uses I2C communication.

| APDS-9960 | Arduino Nano |
|---|---|
| SDA | A4 |
| SCL | A5 |
| GND | GND |
| VCC/VIN | Appropriate regulated supply |

### Important

The exact power connection depends on the APDS-9960 breakout board.

Some breakout boards include voltage regulation and level shifting, while bare sensor modules may require lower-voltage operation.

**Do not connect an unknown APDS-9960 board directly to 5V without checking its specifications.**

---

# 4. L298N Motor Driver Wiring

## Control Connections

| L298N Pin | Arduino Nano |
|---|---|
| ENA | D5 |
| IN1 | D7 |
| IN2 | D8 |
| IN3 | D9 |
| IN4 | D10 |
| ENB | D6 |
| GND | Common GND |

If the L298N module has ENA/ENB jumper caps installed, remove them when using Arduino PWM speed control.

---

# 5. Motor Connections

### Motor 1 — Left Motor

Connect the first DC gear motor to:

```text
L298N OUT1 → Motor 1 terminal
L298N OUT2 → Motor 1 terminal
```

### Motor 2 — Right Motor

Connect the second DC gear motor to:

```text
L298N OUT3 → Motor 2 terminal
L298N OUT4 → Motor 2 terminal
```

If a motor rotates in the opposite direction from the expected direction, swap its two motor wires.

---

# 6. Battery Wiring

The kit contains:

```text
3 × 18650 3.7V cells
1 × 3-cell 18650 holder
```

If the holder connects the cells in series, the nominal battery voltage is approximately:

```text
3.7V × 3 = 11.1V nominal
```

A fully charged 3-cell series pack can reach approximately:

```text
12.6V
```

### Battery → L298N

Connect the battery pack to the L298N motor supply:

```text
Battery +  → L298N 12V/VMS
Battery -  → L298N GND
```

The exact terminal marking varies between L298N modules.

---

# 7. DC-DC Power Module

The DC-DC module should be used to create a regulated supply for the electronics.

Typical arrangement:

```text
3S Battery
    │
    ▼
DC-DC Converter
    │
    ├── Regulated logic supply
    │
    └── Electronics
```

Before connecting the Arduino:

1. Turn on the battery supply.
2. Measure the DC-DC output using a multimeter.
3. Adjust the converter to the required voltage.
4. Confirm the voltage is stable.
5. Only then connect the electronics.

**Never assume the converter is already set to 5V.**

---

# 8. Common Ground

All electronic control components must share a common ground reference.

```text
Battery GND
     │
     ├── L298N GND
     ├── Arduino GND
     ├── APDS-9960 GND
     ├── Buzzer GND
     └── LED circuit GND
```

A missing common ground can cause unreliable motor control and sensor communication.

---

# 9. LED Wiring

Use the 5mm red LED as a status indicator.

Recommended connection:

```text
Arduino D13
    │
   Resistor
    │
   LED
    │
   GND
```

The resistor limits current through the LED.

Use an appropriate resistor value, such as **220Ω–1kΩ**, depending on the desired LED brightness and circuit configuration.

---

# 10. Buzzer Wiring

For a simple 5V active buzzer:

```text
Arduino D4 → Buzzer +
Arduino GND → Buzzer -
```

The buzzer can be used to provide feedback when a gesture is detected.

Example:

```text
UP    → Short beep
DOWN  → Two beeps
LEFT  → Three beeps
RIGHT → Four beeps
```

If the buzzer draws more current than an Arduino GPIO can safely provide, use a transistor driver instead of connecting it directly to the Arduino pin.

---

# 11. Complete Connection Table

| Component | Pin | Arduino/Power Connection |
|---|---|---|
| APDS-9960 | SDA | A4 |
| APDS-9960 | SCL | A5 |
| APDS-9960 | GND | Common GND |
| APDS-9960 | VCC/VIN | Appropriate regulated supply |
| L298N | ENA | D5 |
| L298N | IN1 | D7 |
| L298N | IN2 | D8 |
| L298N | IN3 | D9 |
| L298N | IN4 | D10 |
| L298N | ENB | D6 |
| L298N | GND | Common GND |
| L298N | OUT1/OUT2 | Motor 1 |
| L298N | OUT3/OUT4 | Motor 2 |
| L298N | Motor Supply | Battery |
| LED | Anode | D13 through resistor |
| LED | Cathode | GND |
| Buzzer | + | D4 |
| Buzzer | - | GND |

---

# 12. Gesture-to-Motor Logic

The intended control logic is:

```text
UP
 ↓
Both motors forward
 ↓
Robot moves forward
```

```text
DOWN
 ↓
Both motors reverse
 ↓
Robot moves backward
```

```text
LEFT
 ↓
Left motor slow/stop
Right motor forward
 ↓
Robot turns left
```

```text
RIGHT
 ↓
Right motor slow/stop
Left motor forward
 ↓
Robot turns right
```

```text
No valid gesture
 ↓
Both motors stop
```

---

# 13. Wiring Diagram

```text
                    ┌────────────────────┐
                    │    APDS-9960       │
                    │  Gesture Sensor    │
                    └──────┬─────┬───────┘
                           SDA   SCL
                            │     │
                           A4    A5
                            │     │
                    ┌───────▼─────▼───────┐
                    │     Arduino Nano    │
                    │                     │
                    │ D5  ───────── ENA   │
                    │ D6  ───────── ENB   │
                    │ D7  ───────── IN1   │
                    │ D8  ───────── IN2   │
                    │ D9  ───────── IN3   │
                    │ D10 ───────── IN4   │
                    └─────────┬───────────┘
                              │
                              ▼
                    ┌────────────────────┐
                    │       L298N        │
                    │   Motor Driver     │
                    │                    │
                    │ OUT1 ─── Motor 1   │
                    │ OUT2 ─── Motor 1   │
                    │ OUT3 ─── Motor 2   │
                    │ OUT4 ─── Motor 2   │
                    └─────────┬──────────┘
                              │
                         Motor Power
                              │
                              ▼
                    ┌────────────────────┐
                    │ 3 × 18650 Battery  │
                    │     Battery Pack   │
                    └─────────┬──────────┘
                              │
                              ▼
                       DC-DC Converter
                              │
                              ▼
                     Regulated Electronics
                         Power Supply
```

---

# 14. Recommended Testing Order

Do not test the complete robot immediately.

### Test 1 — Power

- [ ] Check battery polarity.
- [ ] Measure battery voltage.
- [ ] Check DC-DC output voltage.
- [ ] Confirm regulated output.

### Test 2 — Arduino

- [ ] Connect Nano through USB.
- [ ] Upload a simple Blink sketch.
- [ ] Confirm Arduino is operating.

### Test 3 — APDS-9960

- [ ] Connect SDA.
- [ ] Connect SCL.
- [ ] Connect power and GND.
- [ ] Upload gesture test code.
- [ ] Verify UP/DOWN/LEFT/RIGHT detection.

### Test 4 — Motors

- [ ] Connect L298N.
- [ ] Test Motor 1.
- [ ] Test Motor 2.
- [ ] Verify forward direction.
- [ ] Verify reverse direction.

### Test 5 — Complete Robot

- [ ] Upload final gesture-control code.
- [ ] Lift wheels from the ground.
- [ ] Test UP.
- [ ] Test DOWN.
- [ ] Test LEFT.
- [ ] Test RIGHT.
- [ ] Test STOP.
- [ ] Place robot on the floor after successful testing.

---

# 15. Important Safety Notes

- Never reverse the battery polarity.
- Do not short-circuit 18650 cells.
- Use properly protected/compatible lithium-ion cells and a suitable holder.
- Do not connect raw 3S battery voltage to a 5V-only device.
- Verify the DC-DC output using a multimeter.
- Do not power motors directly from Arduino GPIO pins.
- The L298N should handle the motor current within its actual thermal/current limitations.
- Keep motor wiring secure because motors can generate electrical noise.
- Test the robot with its wheels lifted before floor testing.

# 16. Final Wiring Check

```text
[ ] 3 × 18650 holder connected correctly
[ ] Battery polarity verified
[ ] DC-DC output measured
[ ] Arduino GND connected to common GND
[ ] APDS-9960 SDA → A4
[ ] APDS-9960 SCL → A5
[ ] L298N ENA → D5
[ ] L298N ENB → D6
[ ] L298N IN1 → D7
[ ] L298N IN2 → D8
[ ] L298N IN3 → D9
[ ] L298N IN4 → D10
[ ] Motor 1 → OUT1/OUT2
[ ] Motor 2 → OUT3/OUT4
[ ] LED connected with current-limiting resistor
[ ] Buzzer connected correctly
[ ] Common ground verified
[ ] Motors tested
[ ] Gesture sensor tested
[ ] Complete robot tested
```