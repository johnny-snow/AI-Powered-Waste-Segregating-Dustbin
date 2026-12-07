# AI-Powered-Waste-Segregating-Dustbin
Made with the help of ESP32, ESP32Cam, Servo motors and a ML model.

There are 5 commands that I specified (ranging from 0 to 4). The dustbin has 4 bins and a flap on which the garbage is thrown. The flap is rested on top of bin1.
Two servo motors are used, one to move the base dustbin and the other is the flap, that lets the garbage fall into the desired compartment.

There is an ESP32Cam that takes a photo of the garbage and sends it to a laptop through wifi. The laptop and the ESP32Cam are connected to the same access point of another ESP32 (the main esp). This ESP32 works as the access point and also controls the servo motors.

The base conditions of base servo and the flap both are set to 90 degrees. This was the first step need for this algorithm. The  command follow this --

'1' makes the flap servo turn  to 180 degrees (angles of the servos) thus making the garbage fall in the 1st compartment. 
'4' makes the flap rotate to 0 degrees and thus making is fall on the 4th compartment.
'2' makes the base rotate to 180 degrees and then the flap rotates to 180 to make the garbage fall.
'3' makes the base go o 0 degrees and the flap gores to 0 degrees as well, feeding the garbage to the 3rd compartment.
## Structure

### Front
![Front View of AI-Based Waste Segregation System](images/dustbin_front.jpeg)

### Top
![Top View of AI-Based Waste Segregation System](images/dustbin_top_view..jpeg)
