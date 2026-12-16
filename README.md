# MessyRoomRobot
Arduino code for an autonomous cube-clearing robot, built for the EGME 456 Messy Room Competition. It uses QTI border detection, TCS3200 color sensing and ultrasonic opponent scanning.

## 1. Project Introduction
The Messy Room Competition asks each team to build an autonomous robot that clears cubes from its half of a 4 ft × 4 ft field. The winner was decided by who had fewer cubes left on its half after 60 seconds. The field has a 2 inch black border and is split into red and blue halves. The robot must detect the border and its own half, and it must show an offensive strategy. 

## 2. System Overview
- Mechanical: To majority of the mechanical components used for this project came from the Parallax Board of Education Shield Bot Kit. With the components consisting of two continuous servo motors for the wheels, the aluminum chassis, then a custom designed sled, and finally a servo motor from our own Arduino Kit. The continuous servo motors were used as the driver for the wheels, the aluminum chassis is where we attached all components too, the servo motor would be used to mount the Ultrasonic sensor on. With the entire assembly being required to be with an 8 in x 8 in dimension, not fitting within this dimension would prevent us from competing in the competition. 
- Electronics: All electronic sensors also came from the Parallax Kit, with the components being two QTI sensors, one QY-31 color sensor, and an Ultrasonic sensor. The QTI sensors would be used to detect the 2 in black border, the QY-31 color sensor was used to differentiate the starting color side from the opponent's color, and the Ultrasonic sensor would be used to detect opponents' robots when nearby. 
- Software: For the competition we would only be allowed to use one Arduino IDE code. This code must be able to handle the 3-second start delay, tell the difference between your starting color and your opponent's color, border avoidance, have your periodic sweep or strategic movement, and maintain the required 60-second match timer. 
- How it Fits Together: The sensors would feed one priority loop. With the border detection coming first, followed by detecting opponents color, then be able to reverse for a set amount of time then pivot according to what has been detected. The robot otherwise drives forward, and the Ultrasonic scan only lights the LED and never steers the robot's movement.  

## 3. Design & Development Process
Write your process here...

## 4. Sensing and Control Strategy
Write your sensing/control work here...

## 5. Testing and Performance
Write your test results here...

## 6. Reflection
Write your technical takeaways here...

## 7. Media and Documentation
* [Link to my Arduino Code](paste-url-here)
* [Link to my CAD Files](paste-url-here)
* [Link to Demo Video](paste-url-here)
