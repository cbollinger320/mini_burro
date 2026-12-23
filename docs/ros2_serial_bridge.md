
class bridge(){
    self.zumo = serial.openUSBPort();
    self.incoming = serial.read();
    self.outgoing = command;



}

main(){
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