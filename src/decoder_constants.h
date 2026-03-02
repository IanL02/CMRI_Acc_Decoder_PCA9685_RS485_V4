#ifndef DECODER_CONSTANTS_H
#define DECODER_CONSTANTS_H

// Servo pulse width values (in microseconds)
#define SERVO_MIN_PULSE 500
#define SERVO_MAX_PULSE 2300
#define SERVO_NEUTRAL 1400

// Default servo positions for common configurations
#define SERVO_POSITION_A 1015
#define SERVO_POSITION_B 1800
#define SERVO_POSITION_C 1050

// Device type constants
#define DEVICE_TYPE_ARDUINO 0
#define DEVICE_TYPE_PCA9685 1

// Device configuration constants
#define MAX_DEVICES 26
#define PCA9685_I2C_ADDRESS 0x40
#define CMRI_DEVICE_ADDRESS 1
#define RS485_COMMS_SPEED 9600
#define SERVO_PWM_FREQUENCY 40

// Pin definitions
#define DE_PIN 2
#define RE_PIN 3
#define PCA9685_SDA_PIN A4
#define PCA9685_SCL_PIN A5

// Software version
#define SOFTWARE_VERSION "4.0"

// Hardware Device
#define HARDWARE_DEVICE "Arduino Nano"

#endif // DECODER_CONSTANTS_H
