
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