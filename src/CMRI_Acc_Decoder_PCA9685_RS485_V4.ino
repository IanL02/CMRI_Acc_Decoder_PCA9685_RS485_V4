/*
 * This is an Arduino based decoder that utilizes the I/O available on both the
 * the Arduino board and a PCA9685 PWM driver board.
 *
 * The Arduino can handle digital outputs to drive relays or LED and analogue outputs
 * The PCA9685 can drive Servos and LEDs
 *
 * The digital outputs can be set to flashing, momentary action or latching.
 *
 * Connection to PCA9685
 * I2C connection
 *
 * Arduino Pin A4  - SDA
 * Arduino PIn A5  - SCL
 *
 *
 * Revision History
 *
 * Version 2
 *
 * Combined code to drive both the PCA9685 and the Arduino I/O using the DCC signalling
 * protocol
 *
 * Data for each device is entered in the ConfigureDecoder structure
 * and the number of devices is set in the declaration deviceNumber
 *
 * The software version is output to the serial port on reset and start up
 *
 * Version 3
 * 
 * Functionality added to allow outputs to flash on and off
 * 
 * Version 4.0
 * 
 *  Added comms speed as a constant
 * 
 *  Added additional decoder configs to cover all 16 servos
 * 
 */

// Library's used

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <CMRI.h>
#include <Auto485.h>

// Include the constants header
#include "decoder_constants.h"

// Define the array/table to hold the data

typedef struct {
     byte       output;             // Arduino output, state of output 1=on, 0=off
     int        outputPin;          // Arduino output, pin to drive
     boolean    isDigital;          // Arduino output, true=digital, false=analog. If analog must also set analogValue field
     boolean    isFlasher;          // Arduino output, true=flash output, false=no time, no flash.
     byte       analogValue;        // Arduino output, value to use with analog type.
     int        durationMilli;      // Arduino output, milliseconds to leave output on for.  0 means don't auto off
     boolean    PCA9685;            // Set if a PCA9685 is used
     int        servoAddress;       // PCA9685 port address 1 to 16
     boolean    invertState;        // Reverse the operation of the Servo
     int        clockWise;          // Amount of movement clockwise. Derived from the calibration process
     int        counterClockwise;   // Amount of movement counter clockwise. Derived from the calibration process
     int        Status;             // Store the current state
     int        newState;           // Store the latest state from CMRI

     unsigned long onMilli;         // Used internally for timing
     unsigned long offMilli;        // 

} CMRIAccessoryAddress;

CMRIAccessoryAddress gAddresses[MAX_DEVICES];

// Set up the PCA9685 address
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(PCA9685_I2C_ADDRESS);

// Set up the RS485 object
Auto485 bus(DE_PIN, RE_PIN);

// Set up the CMRI object
CMRI cmri(CMRI_DEVICE_ADDRESS, 24, 48, bus);

//---------------------------------------------------------------------------------------------------------------------
//
// Helper function to configure a single device
//

void configureDevice(int index, int outputPin, boolean isDigital, boolean isFlasher, byte analogValue,
                    int durationMilli, boolean pca9685, int servoAddress, boolean invertState,
                    int clockWise, int counterClockwise) {
     gAddresses[index].output = 0;
     gAddresses[index].outputPin = outputPin;
     gAddresses[index].isDigital = isDigital;
     gAddresses[index].isFlasher = isFlasher;
     gAddresses[index].analogValue = analogValue;
     gAddresses[index].durationMilli = durationMilli;
     gAddresses[index].PCA9685 = pca9685;
     gAddresses[index].servoAddress = servoAddress;
     gAddresses[index].invertState = invertState;
     gAddresses[index].clockWise = clockWise;
     gAddresses[index].counterClockwise = counterClockwise;
     gAddresses[index].Status = 0;
     gAddresses[index].newState = 0;
}

//---------------------------------------------------------------------------------------------------------------------
//
// Set up each device parameters
// Note the table entry number is the device location on the PCA9685
// So servoAddress[0] = the first port (port 0) on the PCA9685
// The clockWise and counterClockwise figures are derived from the calibration process

void ConfigureDecoder() {
     // Relay Output Definitions (Arduino pins)
     configureDevice(0, 4, true, false, 0, 1500, false, 0, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(1, 5, true, false, 0, 500, false, 0, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(2, 6, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(3, 7, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(4, 8, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(5, 9, true, false, 0, 500, false, 0, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(6, 10, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(7, 11, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(8, 12, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(9, 14, true, false, 250, 500, false, 0, false, SERVO_POSITION_C, SERVO_POSITION_B);

     // Servo Output Definitions (PCA9685 ports)
     configureDevice(10, 0, true, false, 0, 500, true, 1, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(11, 0, true, false, 0, 500, true, 2, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(12, 0, true, false, 250, 500, true, 3, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(13, 0, true, false, 0, 500, true, 4, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(14, 0, true, false, 0, 500, true, 5, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(15, 0, true, false, 250, 500, true, 6, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(16, 0, true, false, 0, 500, true, 7, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(17, 0, true, false, 250, 500, true, 8, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(18, 0, true, false, 0, 500, true, 9, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(19, 0, true, false, 0, 500, true, 10, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(20, 0, true, false, 250, 500, true, 11, false, SERVO_POSITION_C, SERVO_POSITION_B);
     configureDevice(21, 0, true, false, 0, 500, true, 12, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(22, 0, true, false, 250, 500, true, 13, false, SERVO_POSITION_C, SERVO_MAX_PULSE);
     configureDevice(23, 0, true, false, 0, 500, true, 14, false, SERVO_POSITION_A, SERVO_POSITION_B);
     configureDevice(24, 0, true, false, 0, 500, true, 15, false, SERVO_MIN_PULSE, SERVO_MIN_PULSE);
     configureDevice(25, 0, true, false, 250, 500, true, 16, false, SERVO_POSITION_C, SERVO_POSITION_B);
}

//---------------------------------------------------------------------------------------------------------------------
//
// Setup
//

void setup() {
     Serial.begin(RS485_COMMS_SPEED);
     bus.begin(RS485_COMMS_SPEED);
     ConfigureDecoder();
     pwm.begin();
     pwm.setPWMFreq(SERVO_PWM_FREQUENCY);

     Serial.print("Software Version: ");
     Serial.println(SOFTWARE_VERSION);

     // Setup output pins for I/O on the Arduino
     for (int i = 0; i < MAX_DEVICES; i++) {
          if (gAddresses[i].PCA9685 == 0) {
               if (gAddresses[i].outputPin > 0) {
                    pinMode(gAddresses[i].outputPin, OUTPUT);
                    digitalWrite(gAddresses[i].outputPin, gAddresses[i].output);
               }
               gAddresses[i].onMilli = 0;
               gAddresses[i].offMilli = 0;
          } else if (gAddresses[i].PCA9685 == 1) {
               if (gAddresses[i].invertState == 0) {
                    pwm.writeMicroseconds(gAddresses[i].servoAddress - 1, gAddresses[i].counterClockwise);
                    gAddresses[i].Status = 0; // Initialize to off state
               } else {
                    pwm.writeMicroseconds(gAddresses[i].servoAddress - 1, gAddresses[i].clockWise);
                    gAddresses[i].Status = 0; // Initialize to off state
               }
          }
     }
}

//---------------------------------------------------------------------------------------------------------------------
//
// Helper functions for output control
//

void setDigitalOutput(int pin, boolean state) {
     digitalWrite(pin, state ? HIGH : LOW);
}

void setAnalogOutput(int pin, byte value) {
     analogWrite(pin, value);
}

void setServoPosition(int address, int microseconds) {
     if (address >= 1 && address <= 16) {
          pwm.writeMicroseconds(address - 1, microseconds);
     }
}

//---------------------------------------------------------------------------------------------------------------------
//
// Main loop
//

void loop() {
     cmri.process(); // Call the CMRI process

     for (int i = 0; i < MAX_DEVICES; i++) {
          // Get the new state from CMRI
          gAddresses[i].newState = cmri.get_bit(i);

          // Handle flasher logic
          if (gAddresses[i].isFlasher && gAddresses[i].Status == 1) {
               // Turn off if on-time expired
               if (gAddresses[i].onMilli != 0 && gAddresses[i].onMilli < millis()) {
                    if (gAddresses[i].PCA9685 == 0 && gAddresses[i].isDigital) {
                         setDigitalOutput(gAddresses[i].outputPin, LOW);
                    } else if (gAddresses[i].PCA9685 == 0 && !gAddresses[i].isDigital) {
                         setAnalogOutput(gAddresses[i].outputPin, 0);
                    } else if (gAddresses[i].PCA9685 == 1) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].counterClockwise);
                    }
                    
                    gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                    gAddresses[i].onMilli = 0;
                    gAddresses[i].output = 0;
               }
               // Turn on if off-time expired
               else if (gAddresses[i].offMilli != 0 && gAddresses[i].offMilli < millis()) {
                    if (gAddresses[i].PCA9685 == 0 && gAddresses[i].isDigital) {
                         setDigitalOutput(gAddresses[i].outputPin, HIGH);
                    } else if (gAddresses[i].PCA9685 == 0 && !gAddresses[i].isDigital) {
                         setAnalogOutput(gAddresses[i].outputPin, gAddresses[i].analogValue);
                    } else if (gAddresses[i].PCA9685 == 1) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].clockWise);
                    }
                    
                    gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
                    gAddresses[i].offMilli = 0;
                    gAddresses[i].output = 1;
               }
          }

          // Update state for devices connected to the I/O pins of the Arduino
          if (gAddresses[i].PCA9685 == 0) {
               // Digital output
               if (gAddresses[i].isDigital) {
                    if (gAddresses[i].newState == 1 && gAddresses[i].newState != gAddresses[i].Status) {
                         setDigitalOutput(gAddresses[i].outputPin, HIGH);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
                         }
                    } else if (gAddresses[i].newState == 0 && gAddresses[i].newState != gAddresses[i].Status) {
                         setDigitalOutput(gAddresses[i].outputPin, LOW);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                         }
                    }
               } 
               // Analog output
               else {
                    if (gAddresses[i].newState == 1 && gAddresses[i].newState != gAddresses[i].Status) {
                         setAnalogOutput(gAddresses[i].outputPin, gAddresses[i].analogValue);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
                         }
                    } else if (gAddresses[i].newState == 0 && gAddresses[i].newState != gAddresses[i].Status) {
                         setAnalogOutput(gAddresses[i].outputPin, 0);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                         }
                    }
               }
          }

          // Update state for devices connected to the PCA9685
          if (gAddresses[i].PCA9685 == 1) {
               // Non-inverted servo
               if (gAddresses[i].invertState == 0) {
                    if (gAddresses[i].newState == 1 && gAddresses[i].newState != gAddresses[i].Status) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].clockWise);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
                         }
                    } else if (gAddresses[i].newState == 0 && gAddresses[i].newState != gAddresses[i].Status) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].counterClockwise);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                         }
                    }
               } 
               // Inverted servo
               else if (gAddresses[i].invertState == 1) {
                    if (gAddresses[i].newState == 1 && gAddresses[i].newState != gAddresses[i].Status) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].counterClockwise);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
                         }
                    } else if (gAddresses[i].newState == 0 && gAddresses[i].newState != gAddresses[i].Status) {
                         setServoPosition(gAddresses[i].servoAddress, gAddresses[i].clockWise);
                         gAddresses[i].Status = gAddresses[i].newState;
                         if (gAddresses[i].isFlasher) {
                              gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                         }
                    }
               }
          }
     }
}
