12/24/2026

We need to process the raw sensor data recieved from the Zumo into meaningful data. To do that, I have decided to create 1 processing node that will subscribe to the raw sensor topics and then process each accordingly. I'm choosing to make 1 node responsible for all sensor processing in order to keep the total number of processes lower and not use as many system resources. Also by making it 1 node, it can use a shared configuration and operate as a finite state machine based on what it messages are available on the ros topics. 

The node will be event driven, using callbacks to trigger processing for every time a new message is recieved. This will stop it from doing unnesecary work if there are no messages arriving, or from getting bogged down by multiple arriving at the same time.

The node will retain the last message it recieves for each message type. It will retain the timestamp as well as the relevant sensor data for each.


**Constructor initialization**
the node on initialization will create persistent variables that will live inside of the node and can be accessed between processing function calls. these will be:

for encoder processing:
- a class/struct used for storing the last recieved encoder packet. it will include timestamp in microseconds, left motor ticks, and right motor ticks. it will be compared against the most recent encoder packet to calculate displacement
- ticks/second converstion factor k, will be a constant used to calculate forward displacement
- constant variable for track separation
- timestamp of last recieved message (used for delta t)
- timestamp of current message (used for delta t)
- a variable to store forward displacement
- a variable to store heading change

**Output**
the node will publish to the ros topic /wheel/odom. it will publish a custom ros message. This message will consist of a complete odometry message, with pose estimation and linear and angular velocity, as well as covariance. This will allow for comparison between EKF filtered odometry and wheel odometry

**The processing function**
The processing function will run everytime a new message is recieved to implement event driven functionality.

**Edge cases**
First encoder message recieved:
- the node should initialize everything at 0 which should allow it to compare properly.
Both encoder counts unchanged:
- that just means displacement is 0, still a valid result
Timestamp rolls over:
- the processor should be able to detect that and still determine the difference in time between readings
Communication interrupted:
- the processor should continue running and simply wait for another message, when it is recieved continue as normal. if the interruption is longer than 200ms, the processing node should set the previous measurement to none in order to reinitialize the baseline and broadcast a warning. this case also applies in a microcontroller restart
Duplicate timestamp:
- processing node should catch that it is the same timestamp and discard the measurement
Negative encoder readings:
- reverse movement, acceptable
Opposite encoder directions:
- rotation in place, acceptable
Physically impossible displacement:
- processing function should validate that the reading makes sense before publishing to topic
Invalid configuration:
- processing function should refuse to start and throw an error
Encoder count rollover:
- should be handled same as timestamp rollover, should use modulus to account for signed 32 bit buffer


**Psuedocode**
CLASS EncoderProcessor

    CONSTRUCTOR:

        initialize constants for track separation
        calculate k for conversion factor

        initialize an instance of a python struct for recieved encoder packet

        initialize the previous measurement to none

        initialize robot pose to start at origin



    FUNCTION process(left, right, timestamp_us):

        // Handle initialization
        if the previous measurment = none,
            set a baseline flag to true
            set the current measurement to left right and timestamp
            break out of the function

        // Calculate elapsed time
        elapsed time = timestamp_us - previous timestamp

        // Validate measurement interval
        if elapsed time >= measurment limit

        // Calculate encoder differences
        compare left, right against values in the last encoder message

        // Validate physical plausibility
        validate based on known maximum displacement per second conversion factor

        // Convert encoder differences to meters
        convert using the equations established and save to local variable

        // Calculate forward displacement
        calculate using equation established and save to a local variable

        // Calculate heading change
        calculate using equation and save to local variable

        // Calculate linear and angular velocity
        calculate and save to a an OdometryResult object

        // Integrate robot pose
        calculate pose estimate based on linear and angular velocity and save to odometry result

        // Update previous measurement
        set the previous measurement to this measurement

        // Return OdometryResult
        return