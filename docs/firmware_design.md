12/23/2026
The firmware on the Zumo32U4 is designed by myself. The current design is a time-based scheduler using a continually executing main loop. Sensor aquisition is scheduled independently using microsecond timestamps, allowing serial communication and command processing between sensor collection. I'm using the Zumo32U4 library to simplify the sensor polling of the wheel encoders (ENC), Inertial Measurement Unit (IMU) and 4 IR Proximity Sensors (PRX) on the robot. It features bi-directional USB serial communication to a Raspberry Pi 4 2GB as it's companion computer, and a watchdog that is run every loop iteration to check for valid motor commands.

Watchdog
A software watchdog checks the time since the last validated and executed motor command. If the motors are active and 250ms have elapsed since the last motor command was executed, the motors are commanded to stop. Only valid motor commands reset the watchdog's timer. 
Processing incoming commands:

Reading commands over serial:
A command is sent over the serial usb port from the raspberry pi in a CSV messaging format (CMD,100,-100) where it is read and stored in a 24 character array (3 seven character fields, 2 commas, and a null terminator). This function's variables are static so that the memory allocation is saved and can be referenced between function calls. The readMotorCommand(char tokens[3][8]) function is what handles the ingestion of the command over serial and determining when a completed command is recieved. It recieves each character of the command one-by-one and detects the end of a command by a \n or \r character. It saves the raw command in the 'command' variable as a string. If the command contains a null byte ('\0') or is too long, the function will discard it. This is validating the structure of the recieved command.

Parsing commands:
The command is parsed by the parseCommand(command, tokens) function, where 'command' is the previously read command and tokens is the array that the string will be split into. 

Validating commands:
The validateCommand(const char tokens[3][8], MotorCommand& command) reads the parsed command by reference, and extracts the motor command values, verifies that they are within the acceptable power range, then updates a MotorCommand object with the commanded speeds for each motor. The function must convert the values from strings to integers using strtol.