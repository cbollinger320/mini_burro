12/23/2026
The firmware on the Zumo32U4 is designed by myself. The current design is a simple non-blocking polling loop that runs every cpu cycle. I'm using the Zumo32U4 library to simplify the sensor polling of the wheel encoders (ENC), Inertial Measurement Unit (IMU) and 4 IR Proximity Sensors (PRX) on the robot. It features bi-directional USB serial communication to a Raspberry Pi 4 2GB as it's companion computer, and a watchdog that is run every loop iteration to check for valid motor commands.

Watchdog
The loop starts by checking the watchdog function to check if the last recieved motor command is still valid. If so, it will parse the command, validate it for structure and properly formatted, then execute it and update the time of last execution for the watchdog.

Processing incoming commands:

Reading commands over serial:
A command is sent over the serial usb port from the raspberry pi in a CSV messaging format (CMD,100,-100) where it is read and stored in a 24 character array (3 seven character fields, 2 commas, and a null terminator). The readMotorCommand(char tokens[3][8]) function is what handles the ingestion of the command over serial and determining when a completed command is recieved. It recieves each character of the command one-by-one and detects the end of a command by a \n or \r character. It saves the raw command in the 'command' variable as a string. If the command contains a null byte (/0) or is too long, the function will discard it. This is validating the structure of the recieved command.

Parsing commands:
The command is parsed by the parseCommand(command, tokens) function, where 'command' is the previously read command and tokens is the array that the string will be split into. 

Validating commands:
The validateCommand(const char tokens[3][8], MotorCommand& command) reads the parsed command by reference, and extracts the motor command values, verifies that they are within the acceptable power range, then updates a MotorCommand object with the commanded speeds for each motor. The function must convert the values from strings to integers using strtol.