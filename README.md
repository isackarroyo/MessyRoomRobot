# MessyRoomRobot
Arduino code for an autonomous cube-clearing robot, built for the EGME 456 Messy Room Competition. It uses QTI border detection, TCS3200 color sensing and ultrasonic opponent scanning.

## 1. Project Introduction
The Messy Room Competition asks each team to build an autonomous robot that clears cubes from its half of a 4 ft × 4 ft field. The winner was decided by who had fewer cubes left on its half after 60 seconds. The field has a 2 inch black border and is split into red and blue halves. The robot must detect the border and its own half, and it must show an offensive strategy. 

## 2. System Overview
- Mechanical: To majority of the mechanical components used for this project came from the Parallax Board of Education Shield Bot Kit. With the components consisting of two continuous servo motors for the wheels, the aluminum chassis, then a custom designed sled, and finally a servo motor from our own Arduino Kit. The continuous servo motors were used as the driver for the wheels, the aluminum chassis is where we attached all components too, the servo motor would be used to mount the Ultrasonic sensor on. With the entire assembly being required to be with an 8 in x 8 in dimension, not fitting within this dimension would prevent us from competing in the competition. 
- Electronics: All electronic sensors also came from the Parallax Kit, with the components being two QTI sensors, one QY-31 color sensor, and an Ultrasonic sensor. The QTI sensors would be used to detect the 2 in black border, the QY-31 color sensor was used to differentiate the starting color side from the opponent's color, and the Ultrasonic sensor would be used to detect opponents' robots when nearby. 
- Software: For the competition we would only be allowed to use one Arduino IDE code. This code must be able to handle the 3-second start delay, tell the difference between your starting color and your opponent's color, border avoidance, have your periodic sweep or strategic movement, and maintain the required 60-second match timer. This would require numerous testing for each individual component and for the final code that would be used for the competition. 
- How it Fits Together: The sensors would feed one priority loop. With the border detection coming first, followed by detecting opponents color, then be able to reverse for a set amount of time then pivot according to what has been detected. The robot otherwise drives forward, and the Ultrasonic scan only lights the LED and never steers the robot's movement.  

## 3. Design & Development Process
The design and development of our robot had many changes due to unknown limitations when beginning this project. When first starting we had desired for a pre-planned movement where our robot would move in precious sweeps and turns. This was found to be difficult due to our initial limitations in coding in Arduino IDE. Followed by the numerous testings needed for each individual sensor and the CAD design of the front sled being very time consuming. We then refocused on the basics: driving forward, reversing and turning, and detecting the black border and the red and blue field halves with the QTI sensors and the color sensor. 

First, we began with the drive system by testing two Parallax motors and ensuring they are able to complete basic commands of driving forward, reversing and turning to our desired movements. It is also important to note that we can program the speed of the motors, including how we want the pivot motion to be during the competition. When designing the code, we would take test codes from the Parallax Learn website, then design specific movement for how we wanted the robot to move and act when making decisions during our competition. This required us to test different speeds, and test how long we want the reverse motion and pivots to last since everything is timed based in our code meaning I tell the servos to reverse for 2-seconds and pivot for half a second.

Once completing the drive system we moved to the sensor testing starting with the black border detection taking priority to do this. This required us to test in the classroom in order to have precise measurements, this is due to the lighting of the classroom playing a huge factor to what readings we get. The QTI sensors measure light being reflected off of the black borders so our reading would be unique to the classroom setting, and the same would need to be done for the color sensor. These readings gave us the values the robot uses to decide how to move when it sees each color.

After compiling enough measurements to have an average reading of the red, blue, and black colors on the board and in classroom we were then able to start building and combining all of these components into one autonomous robot. When programming the different sensors to work with the continuous servo motors I went in order of what we felt should take priority, the first being border detection since if our robot when off the playing field we were disqualified for that match of the competition. After testing our code and robot in class using the official play board to ensure when the QTI sensors detect the border they could reverse far enough and pivot to where they will not hit the border immediately and waste too much time. Next, we would again repeat the same steps of testing when integrating the QY-31 color sensor with the continuous servo motors and QTI sensors, however we had to ensure that the QTI sensor took priority by testing the robot's decision making by placing the robot in specific positions where it would have to follow our set of commands. 

Finally, I added an Ultrasonic sensor on a scanning servo motor as a detection system for opponents' robots. The servo motor was programmed to rotate from 60 to 120 degrees, and stop when the sensor detects and object closer than 30 cm. This would be indicated by a green LED lighting up and would turn off after five missing of the ultrasonic sensors not detecting any object in front of it. I made this accessory code to only to report when an object is detected and to not have any influence over steering or movement of the robot. All of these features would be tested multiple times in different positions and scenarios to ensure our code would allow our robot to work how we wanted it to. 

## 4. Sensing and Control Strategy
When implementing these sensors, I was in charge with recording the initial reading, refining these values so they are clear and differentiable, then coding the navigation and control algorithms. 

## 5. Testing and Performance
Write your test results here...

## 6. Reflection
Write your technical takeaways here...

## 7. Media and Documentation
* [Link to my Arduino Code](paste-url-here)
* [Link to my CAD Files](paste-url-here)
* [Link to Demo Video](paste-url-here)
