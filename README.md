# MessyRoomRobot
Arduino code for an autonomous cube-clearing robot, built for the EGME 456 Messy Room Competition. It uses QTI border detection, TCS3200 color sensing and ultrasonic opponent scanning.

## 1. Project Introduction
The Messy Room Competition asks each team to build an autonomous robot that clears cubes from its half of a 4 ft × 4 ft field. The winner was decided by who had fewer cubes left on its half after 60 seconds. The field has a 2 inch black border and is split into red and blue halves. The robot must detect the border and its own half, and it must show an offensive strategy. 

<div align="center">
  <img src="https://github.com/user-attachments/assets/3927c1ce-ccc0-4cee-81c3-ee44327d2c87" alt="Front view of the robot" width="600" />
  <br />
  <em>Front view of the autonomous cube-clearing robot featuring the front plow and servo-mounted ultrasonic sensor.</em>
</div>


## 2. System Overview
- Mechanical: To majority of the mechanical components used for this project came from the Parallax Board of Education Shield Bot Kit. With the components consisting of two continuous servo motors for the wheels, the aluminum chassis, then a custom designed sled, a 5-cell AA battery case, and finally a servo motor from our own Arduino Kit. The continuous servo motors were used as the driver for the wheels, the aluminum chassis is where we attached all components too, the servo motor would be used to mount the Ultrasonic sensor on. With the entire assembly being required to be with an 8 in x 8 in dimension, not fitting within this dimension would prevent us from competing in the competition. 
- Electronics: All electronic sensors also came from the Parallax Kit, with the components being two QTI sensors, one QY-31 color sensor, and an Ultrasonic sensor. The QTI sensors would be used to detect the 2 in black border, the QY-31 color sensor was used to differentiate the starting color side from the opponent's color, and the Ultrasonic sensor would be used to detect opponents' robots when nearby. 
- Software: For the competition we would only be allowed to use one Arduino IDE code. This code must be able to handle the 3-second start delay, tell the difference between your starting color and your opponent's color, border avoidance, have your periodic sweep or strategic movement, and maintain the required 60-second match timer. This would require numerous testing for each individual component and for the final code that would be used for the competition. 
- How it Fits Together: The sensors would feed one priority loop. With the border detection coming first, followed by detecting opponents color, then be able to reverse for a set amount of time then pivot according to what has been detected. The robot otherwise drives forward, and the Ultrasonic scan only lights the LED and never steers the robot's movement.  

## 3. Design & Development Process
The design and development of our robot had many changes due to unknown limitations when beginning this project. When first starting we had desired for a pre-planned movement where our robot would move in precious sweeps and turns. This was found to be difficult due to our initial limitations in coding in Arduino IDE. Followed by the numerous testings needed for each individual sensor and the CAD design of the front sled being very time consuming. We then refocused on the basics: driving forward, reversing and turning, and detecting the black border and the red and blue field halves with the QTI sensors and the color sensor. 

First, we began with the drive system by testing two Parallax motors and ensuring they are able to complete basic commands of driving forward, reversing and turning to our desired movements. It is also important to note that we can program the speed of the motors, including how we want the pivot motion to be during the competition. When designing the code, we would take test codes from the Parallax Learn website, then design specific movement for how we wanted the robot to move and act when making decisions during our competition. This required us to test different speeds, and test how long we want the reverse motion and pivots to last since everything is timed based in our code meaning I tell the servos to reverse for 2-seconds and pivot for half a second.

Once completing the drive system we moved to the sensor testing starting with the black border detection taking priority to do this. This required us to test in the classroom in order to have precise measurements, this is due to the lighting of the classroom playing a huge factor to what readings we get. The QTI sensors measure light being reflected off of the black borders so our reading would be unique to the classroom setting, and the same would need to be done for the color sensor. These readings gave us the values the robot uses to decide how to move when it sees each color.

After compiling enough measurements to have an average reading of the red, blue, and black colors on the board and in classroom we were then able to start building and combining all of these components into one autonomous robot. When programming the different sensors to work with the continuous servo motors I went in order of what we felt should take priority, the first being border detection since if our robot when off the playing field we were disqualified for that match of the competition. After testing our code and robot in class using the official play board to ensure when the QTI sensors detect the border they could reverse far enough and pivot to where they will not hit the border immediately and waste too much time. Next, we would again repeat the same steps of testing when integrating the QY-31 color sensor with the continuous servo motors and QTI sensors, however we had to ensure that the QTI sensor took priority by testing the robot's decision making by placing the robot in specific positions where it would have to follow our set of commands. 

Finally, I added an Ultrasonic sensor on a scanning servo motor as a detection system for opponents' robots. The servo motor was programmed to rotate from 60 to 120 degrees, and stop when the sensor detects and object closer than 30 cm. This would be indicated by a green LED lighting up and would turn off after five missing of the ultrasonic sensors not detecting any object in front of it. I made this accessory code to only to report when an object is detected and to not have any influence over steering or movement of the robot. All of these features would be tested multiple times in different positions and scenarios to ensure our code would allow our robot to work how we wanted it to. 

<div align="center">
  <img src="https://github.com/user-attachments/assets/917b97f5-2e98-4850-b1d6-4871d767963e" alt="Front view of the robot" width="600" />
  <br />
  <em>Side profile illustrating chassis geometry, plow overhang, and wiring layout.</em>
</div>

## 4. Sensing and Control Strategy
When implementing these sensors, I was in charge with recording the initial reading, refining these values so they are clear and differentiable, then coding the navigation and control algorithms for all sensors. The robot would use the QTI, QY-31 color sensor, and the Ultrasonic sensor, and each one would feed a single decision loop on the Arduino. 
- Border Detection: The two QTI sensors measure how much light the surface reflects, and a higher timing reading means a darker surface. From our classroom readings, I set a separate black threshold for each sensor (250 on the left and 370 on the right) because the two sensors did not read identically. When a QTI reads above its threshold, the robot knows that side is on the black border.
- Field Color Detection: The color sensor reads red, green and blue light through filters. Instead of comparing raw numbers, the code compares the proportions of the three readings with reference values we measured for red and blue. This keeps the result more stable when lighting changes. A tolerance means black or in-between surfaces register as unknown. At startup the robot takes several readings and votes on its home color, and during the match it reacts only after two readings in a row show the opponent's color, which filters out single bad readings.
- Opponent Scanning: The ultrasonic sensor on the scanning servo sweeps from 60 to 120 degrees. When it sees an object closer than 30 cm, the servo stops and the LED lights, and it resumes after five missed readings. I wrote it to report only, so it has no influence on steering.
- Control Priority: The program checks things in order. The 60-second match timer is first, then border detection, then the opponent-color response, then a periodic sweep turn, and otherwise driving forward. Border detection comes first because a robot that leaves the field, and wastes time it risks losing the match, so no other reaction can override it. The reactions are timed. For example, the robot reverses for a set time and then pivots until both QTIs read white.

<div align="center">
  <img src="https://github.com/user-attachments/assets/35ea19f9-1f2a-45fc-9973-9e1f99ba7a08" alt="Front view of the robot" width="600" />
  <br />
  <em>Underside view showing dual QTI border sensors, TCS3200 color sensor, drive servos, and 5-AA battery pack.</em>
</div>


## 5. Testing and Performance
Our design goals were for the robot to stay on the field by detecting the black border, identify its home half and the opponent's half, run autonomously for the full 60 seconds after the 3-second start delay, and clear cubes from its side. We tested each system on its own first and then together on the official play board.

For border detection, we placed the robot at different positions and angles near the edge and watched whether it reversed far enough and pivoted away without touching the border again. We adjusted the reverse and pivot times after each round until the reaction wasted little time. The final settings kept in the robot when it came to border detection was that it would reverse for 0.8 seconds and pivot for 0.4 seconds, I designed it this way to guarantee that the robot clears the border. To confirm priority, we put the robot in positions where the border and color sensors could conflict, and the QTI reaction always took priority.

For color detection, we averaged readings of red, blue and black on the board and in the classroom, and used those as references. Classroom lighting changed the readings noticeably, so the final measurements had to be taken in the same conditions we would compete in.

We also tested the ultrasonic scan and LED with objects at several distances and positions. The servo sweeps from 60 to 120 degrees, stops when an object is closer than 30 cm, and the LED stays on until five missed readings. This accessory only reports and doesn't change the movement. When testing the Ultrasonic sensor, we were able to confirm an object is detectable with 25 cm and would vary depending on the size and angle of detection for the object. 

At the competition on December 7 and December 9, our record was 5 wins and 1 loss, with the loss coming in the Semi-Finals of the competition due one of the wires for the QTI sensor coming unplugged during the previous match and no one in my group noticing. During the competition however we notice some irregular movements one being random pivots when no detections decisions should have been made, and when detecting borders the robot would sometimes pivot towards the border I am not sure why exactly and wish we had more time with the robot to investigate. Compared with our goals, the robot exceeds the goals of staying on the field, identifying the field halves, and clearing cubes from its own half. 

## 6. Reflection
The biggest technical takeaway was that sensor readings depend on the environment. The QTI and color sensor values changed with classroom lighting, so thresholds only worked when they were measured in the conditions we competed in. Comparing the proportions of the red, green and blue readings was more stable than comparing raw numbers, and requiring two color readings in a row before reacting kept single bad reads from triggering the robot.

We also learned that the order of the checks in the program decides the robot's behavior. Border detection had to come first, and each reaction runs to completion before the next check, so the robot cannot react to anything else, including the 60-second timer, in the middle of a reverse or pivot. Because everything is time-based, the reverse and pivot lengths needed repeated testing, and small changes made a visible difference to whether the robot turned back toward the border. Adding a third servo also showed that power matters: extra servos need a stable supply and a shared ground so they don't disturb the sensors.

If I did this project again, I would start with the Arduino coding and the individual sensor tests much earlier, because our first plan of pre-programmed sweeps and turns was too ambitious for our starting experience. I would also spend less time on the front-sled CAD, which took longer than expected, and test the whole system on the play board sooner. I would use the ultrasonic data to steer toward opponents or cubes, not only to light the LED, and add a clock check inside the long reverse and pivot loops for an exact stop at 60 seconds.

## 7. Media and Documentation
* [Arduino Control Code](https://github.com/isackarroyo/MessyRoomRobot/blob/main/moveandping.ino)
* [SolidWorks Engineering Drawing (PDF)](https://github.com/isackarroyo/MessyRoomRobot/blob/main/frontbladeshort.SLDPRT)
* [Robot Practice Demo Video](https://drive.google.com/file/d/1iJOYKy_KxwJ87nZ35HR8_fz2PK_lJ8Tu/view?usp=sharing)
* [Robot Competition Demo Video (Red-Side)](https://drive.google.com/file/d/18_OtPXnm6SYnuEo6L_oP_35YgpqhztN-/view?usp=sharing)

