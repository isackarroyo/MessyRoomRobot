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
The design and development of our robot had many changes due to unknown limitations when beginning this project. When first starting we had desired for a pre-planned movement where our robot would move in precious sweeps and turns. This was found to be difficult due to our initial limitations in coding in Arduino IDE. Followed by the numerous testings needed for each individual sensor and the CAD design of the front sled being very time consuming. When designing the robot, we then wanted to ensure it could complete the basics of being able to drive forward, reverse, and turn, then being able to identify the black borders and the different color using the QTI and QY-31 color sensor. 

First, we began with the drive system by testing two Parallax motors and ensuring they are able to complete basic commands of driving forward, reversing and turning to our desired movements, it is also important to note that we can program the speed of the motors including how we want the pivot motion to be during the competition. When designing the code, we would take test codes from the Parallax Learn website. then design specific movement for how we wanted the robot to move and act when making decisions during our competition. This required us to test different speeds, and test how long we want the reverse motion and pivots to last since everything is timed base code meaning I tell the servos to reverse for 2-seconds and pivot for half a second.

Once completing the drive system we moved to the sensor testing starting with the black border detection taking priority to do this, we would need to test in the classroom in order to have precise measurements, this is due to the lighting of the classroom playing a huge factor to what readings we get. The QTI sensors measure light being reflected off of the black borders so our reading would be unique to the classroom setting, and the same would go for the color sensor. The light measurements we get from our test would then allow us to program our robot on how to move when detecting these different values. 

After compiling enough measurements to have an average reading of the red, blue, and black colors on the board and in classroom we were then able to start building and combining all of these components into one autonomous robot. 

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
