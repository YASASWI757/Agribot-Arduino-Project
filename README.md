# Bluetooth-Controlled Soil Moisture Rover

A 4-wheel, car-style rover controlled over Bluetooth, with a servo-mounted
soil moisture sensor that swings out on command to take a reading.

## Features
- Bluetooth control (HC-05 / HC-06) via any Serial Bluetooth Terminal app
- 4-motor drive (forward, backward, left, right, stop) through an L298N motor driver
- Servo-actuated soil moisture sensor arm
- Real-time moisture readings printed over Serial

## Hardware Used
- Arduino Uno (or compatible)
- HC-05 / HC-06 Bluetooth module
- L298N motor driver
- 4x DC motors (car chassis)
- SG90 (or similar) servo motor
- Soil moisture sensor (analog output)

## Wiring

| Component            | Arduino Pin |
|-----------------------|-------------|
| Bluetooth RX          | TX          |
| Bluetooth TX          | RX          |
| Servo signal          | D9          |
| Soil moisture (analog)| A0          |
| Motor Driver IN1      | D4          |
| Motor Driver IN2      | D5          |
| Motor Driver IN3      | D6          |
| Motor Driver IN4      | D7          |
| Motor Driver ENA      | D10         |
| Motor Driver ENB      | D11         |

## Bluetooth Commands

| Command | Action                              |
|---------|--------------------------------------|
| `F`     | Move forward                          |
| `B`     | Move backward                         |
| `L`     | Turn left                             |
| `R`     | Turn right                            |
| `S`     | Stop                                  |
| `M`     | Swing out sensor & read soil moisture |

## Getting Started
1. Wire the components as described above.
2. Open `soil_moisture_rover.ino` in the Arduino IDE.
3. Select your board and port, then upload.
4. Pair your phone with the Bluetooth module.
5. Open a Bluetooth terminal app and send the commands above.

## Future Improvements
- Add moisture threshold logic (e.g. auto-alert when soil is too dry)
- Add obstacle avoidance with an ultrasonic sensor
- Log moisture readings with timestamps to an SD card or cloud service

## License
MIT
