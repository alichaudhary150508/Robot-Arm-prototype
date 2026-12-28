# Cardboard Robot Arm Prototype

A lightweight prototype of a 2-servo robot arm built mostly from layered cardboard, controlled by a joystick and Arduino. Built to test two basic joint movements and simple code quickly before upgrading to sturdier parts. Expect some cardboard flex and wear as you test reach, angles, and early ideas.


## Parts Used
* Arduino Uno R3
* 2x Servo motors
* 1x Joystick module (controls the arm)
* 1x Red LED
* 1x Green LED
* 2x 220 kΩ resistors (for the LEDs)
* 1x Breadboard
* Cardboard and jumper wires

## Behavior
* **Joystick left or down:** Moves the arm and turns on the **red LED**.
* **Joystick up or right:** Moves the arm and turns on the **green LED**.
* **Clicking the joystick:** Both servos move to `90°`, and the **red and green LEDs flash** until the move finishes.

## How to Run
1. Open the sketch inside the `arduino/` folder using the Arduino IDE.
2. Select **Arduino Uno** and your serial port.
3. Click **Upload**.

## Known Issues & Problems faced with Solution
* Problem: Servos start to move on their own.
* Solution: Took the joystick out of the breadboard and attached M-F wires to the joystick and breadboard.

* Problem: The servos glitch near 90° when holding the reset button because updating both angles together with OR conditions makes one overshoot and pull the other back.
* Solution: Created separate if statements for each of the servos positions instead of putting it into one and using "or".  
