#include <string.h>
#include <Wire.h>
#include <Zumo32U4.h>

//Hardware objects
Zumo32U4IMU imu;
Zumo32U4Encoders encoders;
Zumo32U4Motors motors;
Zumo32U4ProximitySensors proxSensors;

  // Polling intervals (milliseconds)
constexpr uint32_t IMU_INTERVAL = 20000UL;
constexpr uint32_t ENCODER_INTERVAL = 20000UL;
constexpr uint32_t PROX_INTERVAL = 100000UL;

// watchdog variables
constexpr uint32_t MOTOR_TIMEOUT = 250000UL;

uint32_t lastMotorCommand = 0;

bool motorsActive = false;



struct SensorData
{
  // Encoders
  int32_t leftTicks = 0;
  int32_t rightTicks = 0;
  uint32_t encoderTimestamp = 0;

  // IMU accelerometer
  int16_t ax = 0;
  int16_t ay = 0;
  int16_t az = 0;

  // IMU gyroscope
  int16_t gx = 0;
  int16_t gy = 0;
  int16_t gz = 0;

  uint32_t imuTimestamp = 0;

  // Proximity sensors
  uint8_t left_sensor = 0;
  uint8_t center_left_sensor = 0;
  uint8_t center_right_sensor = 0;
  uint8_t right_sensor = 0;

  uint32_t proxTimestamp = 0;
};
SensorData sensorData;

struct MotorCommand
{
  int16_t leftSpeed = 0;
  int16_t rightSpeed = 0;
};

void readEncoders(SensorData& data)
{
  data.encoderTimestamp = micros();

  data.leftTicks += encoders.getCountsAndResetLeft();
  data.rightTicks += encoders.getCountsAndResetRight();
}

void readImu(SensorData& data)
{
  data.imuTimestamp = micros();
  
  imu.read();

  data.ax = imu.a.x;
  data.ay = imu.a.y;
  data.az = imu.a.z;

  data.gx = imu.g.x;
  data.gy = imu.g.y;
  data.gz = imu.g.z;
}

void readProxSensors(SensorData& data)
{
  data.proxTimestamp = micros();
  
  proxSensors.read();

  data.left_sensor = proxSensors.countsLeftWithLeftLeds();
  data.center_left_sensor = proxSensors.countsFrontWithLeftLeds();
  data.center_right_sensor = proxSensors.countsFrontWithRightLeds();
  data.right_sensor = proxSensors.countsRightWithRightLeds();
}

// Split exactly three nonempty fields. Only use tokens when parsing succeeds. Parsed command is available in tokens
bool parseCommand(const char *command, char tokens[3][8])
{
  for (uint8_t i = 0; i < 3; i++)
  {
    size_t length = strcspn(command, ",");
    if (length == 0 || length >= sizeof(tokens[i])) return false;

    memcpy(tokens[i], command, length);
    tokens[i][length] = '\0';
    command += length;

    if (i == 2) return *command == '\0';
    if (*command != ',') return false;
    command++;
  }
  return false;
}

bool validateCommand(const char tokens[3][8], MotorCommand& command)
{
  // Verify command identifier
  if (strcmp(tokens[0], "CMD") != 0)
  {
    return false;
  }

  char* end;

  // Convert left motor value
  long left = strtol(tokens[1], &end, 10);

  if (end == tokens[1] || *end != '\0')
  {
    return false;
  }

  // Convert right motor value
  long right = strtol(tokens[2], &end, 10);

  if (end == tokens[2] || *end != '\0')
  {
    return false;
  }

  // Verify motor power limits
  if (left < -400 || left > 400 || right < -400 || right > 400)
  {
    return false;
  }

  // Store validated command
  command.leftSpeed = static_cast<int16_t>(left);
  command.rightSpeed = static_cast<int16_t>(right);

  return true;
}

// reads the serial stream one character at a time and returns true when a complete command has been received. The command is parsed into tokens and stored in the provided array.
bool readMotorCommand(char tokens[3][8])
{
  // Three 7-character fields, two commas and a null terminator.
  static char command[24];
  static uint8_t length = 0;
  static bool discard = false;

  int incoming = Serial.read();
  if (incoming < 0) return false;

  // detects the end of the command line and attempts to parse the command if it is valid.
  if (incoming == '\n' || incoming == '\r')
  {
    command[length] = '\0';
    length = 0;
    bool valid = !discard && parseCommand(command, tokens);
    discard = false;
    return valid;
  }

  // Discard the whole line if it is too long or contains a null byte.
  if (incoming == '\0' || length >= sizeof(command) - 1) discard = true;
  if (!discard) command[length++] = incoming;
  return false;
}

// Processes the motor command only after an completed command is recieved. the command must be validated to be processed, otherwise it skips it.
void processMotorCommands()
{
  char tokens[3][8];
  MotorCommand command;

  // Process up to 32 incoming bytes per loop
  for (uint8_t i = 0; i < 32 && Serial.available() > 0; i++)
  {
    if (readMotorCommand(tokens))
    {
      if (validateCommand(tokens, command))
      {
        motors.setSpeeds(
          command.leftSpeed,
          command.rightSpeed
        );

        lastMotorCommand = micros();

        motorsActive =
          command.leftSpeed != 0 ||
          command.rightSpeed != 0;
      }
    }
  }
}

void checkMotorWatchdog()
{
  if (motorsActive &&
      micros() - lastMotorCommand >= MOTOR_TIMEOUT)
  {
    motors.setSpeeds(0, 0);
    motorsActive = false;
  }
}

void sendImuPacket(const SensorData& data)
{
  Serial.print(F("IMU,"));

  Serial.print(data.imuTimestamp);
  Serial.print(',');

  Serial.print(data.ax);
  Serial.print(',');
  Serial.print(data.ay);
  Serial.print(',');
  Serial.print(data.az);
  Serial.print(',');

  Serial.print(data.gx);
  Serial.print(',');
  Serial.print(data.gy);
  Serial.print(',');
  Serial.println(data.gz);
}

void sendEncoderPacket(const SensorData& data)
{
  Serial.print(F("ENC,"));

  Serial.print(data.encoderTimestamp);
  Serial.print(',');

  Serial.print(data.leftTicks);
  Serial.print(',');
  Serial.println(data.rightTicks);
}

void sendProxPacket(const SensorData& data)
{
  Serial.print(F("PRX,"));

  Serial.print(data.proxTimestamp);
  Serial.print(',');

  Serial.print(data.left_sensor);
  Serial.print(',');
  Serial.print(data.center_left_sensor);
  Serial.print(',');
  Serial.print(data.center_right_sensor);
  Serial.print(',');
  Serial.println(data.right_sensor);
}

void sendSensorPacket(const SensorData& data)
{
  // Timestamp
  // Serial.print(data.timestamp);
  Serial.print(',');

  // Encoders
  Serial.print(data.leftTicks);
  Serial.print(',');
  Serial.print(data.rightTicks);
  Serial.print(',');

  // Accelerometer
  Serial.print(data.ax);
  Serial.print(',');
  Serial.print(data.ay);
  Serial.print(',');
  Serial.print(data.az);
  Serial.print(',');

  // Gyroscope
  Serial.print(data.gx);
  Serial.print(',');
  Serial.print(data.gy);
  Serial.print(',');
  Serial.print(data.gz);
  Serial.print(',');

  // Proximity sensors
  Serial.print(data.left_sensor);
  Serial.print(',');
  Serial.print(data.center_left_sensor);
  Serial.print(',');
  Serial.print(data.center_right_sensor);
  Serial.print(',');
  Serial.println(data.right_sensor);
}




void setup() {
  // Initialize USB serial communication
  Serial.begin(115200);

  // Initialize I2C communication
  Wire.begin();

  // Initialize IMU
    if (!imu.init())
    {
        while (true)
        {
            Serial.println("IMU initialization failed!");
            delay(1000);
        }
    }

  imu.enableDefault();

  // Initialize encoders
  encoders.init();

  // Zero encoder counts
  encoders.getCountsAndResetLeft();
  encoders.getCountsAndResetRight();

  // init all 3 prox sensors (front, left, right)
  proxSensors.initThreeSensors();

  // Ensure motors are stopped
  motors.setSpeeds(0, 0);


}

void loop()
{
  uint32_t startTime;
  uint32_t duration;

  static uint32_t lastImuRead = 0;
  static uint32_t lastEncoderRead = 0;
  static uint32_t lastProxRead = 0;
  static uint32_t lastSerialSend = 0;

  checkMotorWatchdog();
  processMotorCommands();

  uint32_t now = micros();

  // IMU - 100 Hz
  if (now - lastImuRead >= IMU_INTERVAL)
  {
    lastImuRead += IMU_INTERVAL;
    // startTime = micros();

    readImu(sensorData);
    sendImuPacket(sensorData);
    // duration = micros() - startTime;
  }

  // Encoders - 50 Hz
  if (now - lastEncoderRead >= ENCODER_INTERVAL)
  {
    lastEncoderRead += ENCODER_INTERVAL;
    // startTime = micros();
    readEncoders(sensorData);
    sendEncoderPacket(sensorData);
    // duration = micros() - startTime;
  }

  // Proximity sensors - 10 Hz
  if (now - lastProxRead >= PROX_INTERVAL)
  {
    lastProxRead += PROX_INTERVAL;
    // startTime = micros();
    readProxSensors(sensorData);
    sendProxPacket(sensorData);
    // duration = micros() - startTime;
  }

  // // Serial transmission - 50 Hz
  // if (now - lastSerialSend >= SERIAL_INTERVAL)
  // {
  //   lastSerialSend = now;
  //   sensorData.timestamp = now;
  //   // sendSensorPacket(sensorData);
  //   Serial.print("Execution time: ");
  //   Serial.println(duration);
  // }
}
