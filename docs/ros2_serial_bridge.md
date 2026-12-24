# ROS 2 serial bridge

## Callback and motor control walkthrough

*Written by ChatGPT. The original design notes are preserved below.*

The ROS executor runs two callbacks while `rclpy.spin(node)` is active. Both use the same `Control` object. The subscription stores requests and the timer decides when to send them.

| Trigger | Callback | Calls | Example calls in one second |
| --- | --- | --- | --- |
| A motor message is delivered | `Bridge.command(msg)` | `Control.request()` | 5 each for 5 delivered messages |
| The 5 ms timer fires | `Bridge.update()` | `Control.tick()` when driving is enabled | 200 each on schedule with driving enabled |

With motors disabled, the timer keeps polling sensors. The bridge skips the motor subscription and `tick()`. Here, `tick()` means one control check. Encoder ticks measure shaft rotation.

### Registration and shared state

Register the functions themselves (`self.update` and `self.command`) so ROS can call them later. [bridge.py](../ros2_ws/src/mini_burro_bridge/mini_burro_bridge/bridge.py) owns the serial port and [control.py](../ros2_ws/src/mini_burro_bridge/mini_burro_bridge/control.py) owns the following state.

```text
STOP = (0, 0)
target = STOP
active = false
encoder_time = command_time = negative infinity
next_send = 0
limit = configured power limit (default 100)

IF motors enabled:
    Subscribe to zumo/motor_power with callback Bridge.command
Register Bridge.update on a steady 5 ms timer
```

### When a motor message arrives

Only an accepted ROS request refreshes command_time. Repeating an old command over USB must never extend its lifetime.

```text
FUNCTION Bridge.command(msg):
    now = monotonic time in seconds
    IF control.request(msg.left, msg.right, now) is false:
        Warn about stale encoder data or excessive motor power

FUNCTION Control.request(left, right, now):
    IF now - encoder_time >= 0.150 OR max(abs(left), abs(right)) > limit:
        target = STOP
        RETURN false

    target = (left, right)
    command_time = now
    RETURN true
```

### Every 5 ms

The timer checks expiration before processing newly arrived sensor data. A new encoder packet alone cannot restart an expired movement request.

```text
FUNCTION Bridge.update():
    IF motors enabled:
        power = control.tick(monotonic time in seconds)
        IF power is not None:
            Send CMD,left,right over USB using the returned power pair

    FOR each valid packet returned by link.poll():
        IF packet.kind == ENC:
            control.encoder_time = monotonic time in seconds

        Look up the message class, frame and ordered fields in ROUTES[packet.kind]
        Create a message of that class
        Set header.stamp to ROS receipt time and header.frame_id to the frame
        Copy packet.timestamp_us into msg.zumo_us
        Copy packet.values into the corresponding fields in order
        Publish the message using outputs[packet.kind]

    IF link.rejected changed:
        Copy the link's rejection total and issue a rate-limited warning

FUNCTION Control.tick(now):
    IF now - command_time >= 0.150 OR now - encoder_time >= 0.150:
        target = STOP

    IF target == STOP:
        IF active:
            active = false
            next_send = now
            RETURN STOP
    ELSE IF now >= next_send:
        next_send = now + 0.050
        active = true
        RETURN target

    RETURN None
```

### Trace a single request

Assume fresh encoder packets continue to arrive, the timer runs on schedule, and a forward request arrives just before the first check. Times are relative to that request.

| Elapsed | Result of tick() | USB action |
| --- | --- | --- |
| 0 ms | (100, 100) | Send forward |
| 5 ms | None | Send nothing |
| 50 ms | (100, 100) | Repeat forward |
| 100 ms | (100, 100) | Repeat forward |
| 150 ms | (0, 0) | Send stop because the request expired |
| 155 ms | None | Already stopped |

An explicit stop received at 60 ms would bypass the 100 ms transmission deadline at the next timer check. On shutdown the bridge attempts a final stop if driving is enabled and closes the port even if the write fails. The Zumo's separate 250 ms firmware watchdog covers loss of serial commands while its main loop continues running.

---

## Original design notes

<details>
<summary>Earlier pseudocode and working template (kept for comparison)</summary>

```text

IMU = {(name, IMUCounts), (topic_address, 'zumo/imu_counts'), (link?, imu_link), (values_recieved, 'ax ay az gx gy gz'.split())}
ENC = {(name, EncoderTicks), (topic_address, 'zumo/encoder_ticks'), (link?, base_link), (values_recieved, (left, right))}
PRX = {(name, Proximity), (topic_address, 'zumo/prox'), (link?, base_link), (values_recieved, (left, front_left, front_right, right))}
CMD = {(name, MotorPower), (topic_address, 'zumo/motor_power), self.command?}

class bridge(){
    def __init__(self):
    super.__init__("zumo_bridge")
    self.port = #ZUMO PORT
    self.link = ZumoSerial(port)
    self.ENCPublisher = ros2.createPublisher(ENC)
    self.IMUPublisher = ros2.createPublisher(IMU)
    self.PRXPublisher = ros2.createPublisher(PRX)

    self.last

    self.command = (0,0)
    if self.motor_control == true:
        self.CMDSubscriber = ros2.createSubscriber(CMD)
    
    self.create_timer(.005, self.update())
    
    self.incoming = serial.read();
    self.outgoing = command;

    def motorCommandCallback(message)

}

main(){
    rclpy.init()

    node = Bridge()

    rclpy.spin(node)

    node.destroy_node(node)

    rclpy.shutdown()
    
    while not KeyboardInterrupt{
        serial.write(outgoing)
        self.incoming = self.zumo.read()
        switch:
            (isENC(self.incoming))
                ros2.publish(self.incoming, '/zumo/odom')
            (isIMU(self.incoming))
                ros2.publish(self.incoming, 'zumo/imu')
            (isPRX(self.incoming))
                ros2.publish(self.incoming, 'zumo/prx')
    }
}




follow this template:
CLASS SerialBridge

    INITIALIZE:

        // Initialize ROS2 resources

        // Initialize serial communication

        // Create publishers

        // Create subscribers

        // Initialize persistent state

        // Register timer

        def __init__(self):
        super.__init__("zumo_bridge")
        self.port = #ZUMO PORT
        self.link = ZumoSerial(port)
        self.ENCPublisher = ros2.createPublisher(ENC)
        self.IMUPublisher = ros2.createPublisher(IMU)
        self.PRXPublisher = ros2.createPublisher(PRX)

        self.last

        self.command = (0,0)
        if self.motor_control == true:
            self.CMDSubscriber = ros2.createSubscriber(CMD)

        self.create_timer(.005, self.update())

        self.incoming = serial.read();
        self.outgoing = command;


    FUNCTION motorCommandCallback(message):

        // What must be validated?

        // What information must be stored?

        // What timestamp should be updated?



        


    FUNCTION update():

        // Check motor command expiration

        // Check communication health

        // Determine whether to transmit a command

        // Receive available serial packets

        // Process each completed packet

        if drive mode is on:
            if there is an incoming drive command from keyboard:
                send the command over serial link
        for every packet we get from poll():
            the message type will equal packet[kind]
            fill in all of the corresponding information in the message from the Packet object
            send the message using the appropriate publisher
        if any packets rejected:
            increment total rejected packet count


    FUNCTION publishEncoder(packet):

        // Construct and publish encoder message
        construct an instance of itself
        push the packet to the correct topic address


    FUNCTION publishIMU(packet):

        // Construct and publish IMU message
    construct an instance of itself
        push the packet to the correct topic address

    FUNCTION publishProximity(packet):

        // Construct and publish proximity message
        construct an instance of itself
        push the packet to the correct topic address


    FUNCTION shutdown():

        // Safely release resources
        try to send a stop command over usb serial immediately
        close the serial port
        shutdown the node and destroy any associated publishers and subscribers


MAIN:

    // Initialize ROS2

    // Instantiate node

    // Execute callbacks

    // Shutdown
```

</details>
