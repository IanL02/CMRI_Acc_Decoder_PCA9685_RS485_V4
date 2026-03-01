/*
 * This is a Arduino based decoder that utilizes the I/O available on both the
 * the Arduino bard and a PCA9685 PWM driver board.
 *
 * The Arduino can handle digintal outputs to drive realys or LED and analogue outputs
 * The PCA9685 can drive Servo's and LED
 *
 * The digital outputs can be set to flashing, momentary action or laching.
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
 * and the number of devices is set in the declration deviceNumber
 *
 * The software version is output to the serial port on reset and start up
 *
 * Version 3
 * 
 * Functionaly added to allow outputs to flash on and off
 * 
 * Version 4.0
 * 
 *  Added comms speed as a constant
 * 
 *  Added additional dcoder configs to cover all 16 servo's
 * 
 */

// Libary's used

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <CMRI.h>
#include <Auto485.h>


const int CMRI_ADDR = 1 ;          // CMRI device Address

const int PCA9685Address = 0x40 ;  // PCA9685 I2C address

const int deviceNumber = 26 ;       // Set the number of devices used

const int servo_Freq = 40 ;        // Set the servo update frequency

const int DE_PIN = 2 ;          // Set the pin to be used for the RS485 link

const int RE_PIN = 3 ;

const int CommsSpeed = 9600 ;

const char* softwareVersion = "4.0" ;


// Define the array/table to hold the data

typedef struct

{

     byte       output;             // Arduino output, state of output 1=on, 0=off
     int        outputPin;          // Arduino output, pin to drive
     boolean    isDigital;          // Arduino output, true=digital, false=analog. If analog must also set analogValue field
     boolean    isFlasher;          // Arduino output, true=flash output, false=no time, no flash.
     byte       analogValue;        // Arduino output, value to use with analog type.
     int        durationMilli;      // Arduino output, milliseconds to leave output on for.  0 means don't auto off
     boolean    PCA9685;            // Set if a PCA9685 is used
     int        servoAddress;       // PCA9685 port addrress 1 mto 16
     boolean    invertState;        // Reverse the operation of the Servo
     int        clockWise;          // Amount of movement clockwise. Derived from the calibration process
     int        counterClockwise;  // Amount of movement counter clockwise. Derived from the calibration process
     int        Status;             // Store the current state
     int        newState;           // Store the latest state from CMRI

     unsigned long     onMilli;     // Used internally for timing
     unsigned long     offMilli;    // 


} 

CMRIAccessoryAddress;

CMRIAccessoryAddress gAddresses[deviceNumber];


// Set up the PCA9685 address

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(PCA9685Address); //setup the board address 0

// Set up the RS485 object

Auto485 bus(DE_PIN,RE_PIN);

// Set up the CMRI object

CMRI cmri(CMRI_ADDR,24,48,bus);

//---------------------------------------------------------------------------------------------------------------------
//
// Set up each device peramitiers
// Note the table entry number is the device location on the PCA9685
// So servoAddress[0] = the first port (port 0 ) on the PCA9685
// The clockWise and countercClockwisefigures are derived from the calibration process


void ConfigureDecoder()
{

//   ----------------------------------
//   Relay Output Definitions
//

     gAddresses[0].output = 0;
     gAddresses[0].outputPin = 4;
     gAddresses[0].isDigital = true;
     gAddresses[0].isFlasher = false;
     gAddresses[0].analogValue = 0;
     gAddresses[0].durationMilli = 1500;        // Arduino output, milliseconds to leave output on for.  0 means don't auto off
     gAddresses[0].PCA9685 = 0;               // A 1 Defines if a PCA9685 device is to be used (alway 1 with this program)
     gAddresses[0].servoAddress = 0;          // PCA9685 port addrress 1 to 16
     gAddresses[0].invertState = 0;           // This revises the direction of the serv
     gAddresses[0].clockWise = 1015;          // The amount of movement of the servo when a clockWise command is received
     gAddresses[0].counterClockwise= 1800;   // The amount of movement of the servo when a countercClockwisecommand is received
     gAddresses[0].Status = 0;                // Stores the current state.
     gAddresses[0].newState = 0;

     gAddresses[1].output = 0;
     gAddresses[1].outputPin = 5;
     gAddresses[1].isDigital = true;
     gAddresses[1].isFlasher = false;
     gAddresses[1].analogValue = 0;
     gAddresses[1].durationMilli = 500;
     gAddresses[1].PCA9685 = 0;
     gAddresses[1].servoAddress = 0;
     gAddresses[1].invertState = 0;
     gAddresses[1].clockWise = 1015;
     gAddresses[1].counterClockwise= 1800;
     gAddresses[1].Status = 0;
     gAddresses[1].newState = 0;

     gAddresses[2].output = 0;
     gAddresses[2].outputPin = 6;
     gAddresses[2].isDigital = true;
     gAddresses[2].isFlasher = false;
     gAddresses[2].analogValue = 250;
     gAddresses[2].durationMilli = 500;
     gAddresses[2].PCA9685 = 0;
     gAddresses[2].servoAddress = 0;
     gAddresses[2].invertState = 0;
     gAddresses[2].clockWise = 1050;
     gAddresses[2].counterClockwise= 1800;
     gAddresses[2].Status = 0;
     gAddresses[2].newState = 0;

     gAddresses[3].output = 0;
     gAddresses[3].outputPin = 7;
     gAddresses[3].isDigital = true;
     gAddresses[3].isFlasher = false;
     gAddresses[3].analogValue = 250;
     gAddresses[3].durationMilli = 500;
     gAddresses[3].PCA9685 = 0;
     gAddresses[3].servoAddress = 0;
     gAddresses[3].invertState = 0;
     gAddresses[3].clockWise = 1050;
     gAddresses[3].counterClockwise= 1800;
     gAddresses[3].Status = 0;
     gAddresses[3].newState = 0;

     gAddresses[4].output = 0;
     gAddresses[4].outputPin = 8;
     gAddresses[4].isDigital = true;
     gAddresses[4].isFlasher = false;
     gAddresses[4].analogValue = 250;
     gAddresses[4].durationMilli = 500;
     gAddresses[4].PCA9685 = 0;
     gAddresses[4].servoAddress = 0;
     gAddresses[4].invertState = 0;
     gAddresses[4].clockWise = 1050;
     gAddresses[4].counterClockwise= 1800;
     gAddresses[4].Status = 0;
     gAddresses[4].newState = 0;

     gAddresses[5].output = 0;
     gAddresses[5].outputPin = 9;
     gAddresses[5].isDigital = true;
     gAddresses[5].isFlasher = false;
     gAddresses[5].analogValue = 0;
     gAddresses[5].durationMilli = 500;
     gAddresses[5].PCA9685 = 0;
     gAddresses[5].servoAddress = 0;
     gAddresses[5].invertState = 0;
     gAddresses[5].clockWise = 1015;
     gAddresses[5].counterClockwise= 1800;
     gAddresses[5].Status = 0;
     gAddresses[5].newState = 0;

     gAddresses[6].output = 0;
     gAddresses[6].outputPin = 10;
     gAddresses[6].isDigital = true;
     gAddresses[6].isFlasher = false;
     gAddresses[6].analogValue = 250;
     gAddresses[6].durationMilli = 500;
     gAddresses[6].PCA9685 = 0; 
     gAddresses[6].servoAddress = 0;
     gAddresses[6].invertState = 0;
     gAddresses[6].clockWise = 1050;
     gAddresses[6].counterClockwise= 1800;
     gAddresses[6].Status = 0;
     gAddresses[6].newState = 0;

     gAddresses[7].output = 0;
     gAddresses[7].outputPin = 11;
     gAddresses[7].isDigital = true;
     gAddresses[7].isFlasher = false;
     gAddresses[7].analogValue = 250;
     gAddresses[7].durationMilli = 500;
     gAddresses[7].PCA9685 = 0;
     gAddresses[7].servoAddress = 0;
     gAddresses[7].invertState = 0;
     gAddresses[7].clockWise = 1050;
     gAddresses[7].counterClockwise= 1800;
     gAddresses[7].Status = 0;
     gAddresses[7].newState = 0;

     gAddresses[8].output = 0;
     gAddresses[8].outputPin = 12;
     gAddresses[8].isDigital = true;
     gAddresses[8].isFlasher = false;
     gAddresses[8].analogValue = 250;
     gAddresses[8].durationMilli = 500;
     gAddresses[8].PCA9685 = 0;
     gAddresses[8].servoAddress = 0;
     gAddresses[8].invertState = 0;
     gAddresses[8].clockWise = 1050;
     gAddresses[8].counterClockwise= 1800;
     gAddresses[8].Status = 0;
     gAddresses[8].newState = 0;

     gAddresses[9].output = 0;
     gAddresses[9].outputPin = 14;
     gAddresses[9].isDigital = true;
     gAddresses[9].isFlasher = false;
     gAddresses[9].analogValue = 250;
     gAddresses[9].durationMilli = 500;
     gAddresses[9].PCA9685 = 0;
     gAddresses[9].servoAddress = 0;
     gAddresses[9].invertState = 0;
     gAddresses[9].clockWise = 1050;
     gAddresses[9].counterClockwise= 1800;
     gAddresses[9].Status = 0;
     gAddresses[9].newState = 0;

//   -----------------------------
//   Servo Output definitions
//

     gAddresses[10].output = 0;
     gAddresses[10].outputPin = 0;
     gAddresses[10].isDigital = true;
     gAddresses[10].isFlasher = false;
     gAddresses[10].analogValue = 0;
     gAddresses[10].durationMilli = 500;
     gAddresses[10].PCA9685 = 1;
     gAddresses[10].servoAddress = 1;
     gAddresses[10].invertState = 0;
     gAddresses[10].clockWise = 1015;
     gAddresses[10].counterClockwise= 1800;
     gAddresses[10].Status = 0;
     gAddresses[10].newState = 0;

     gAddresses[11].output = 0;
     gAddresses[11].outputPin = 0;
     gAddresses[11].isDigital = true;
     gAddresses[11].isFlasher = false;
     gAddresses[11].analogValue = 0;
     gAddresses[11].durationMilli = 500;
     gAddresses[11].PCA9685 = 1;
     gAddresses[11].servoAddress = 2;
     gAddresses[11].invertState = 0;
     gAddresses[11].clockWise = 500;
     gAddresses[11].counterClockwise= 0;
     gAddresses[11].Status = 0;
     gAddresses[11].newState = 0;

     gAddresses[12].output = 0;
     gAddresses[12].outputPin = 0;
     gAddresses[12].isDigital = true;
     gAddresses[12].isFlasher = false;
     gAddresses[12].analogValue = 250;
     gAddresses[12].durationMilli = 500;
     gAddresses[12].PCA9685 = 1;
     gAddresses[12].servoAddress = 3;
     gAddresses[12].invertState = 0;
     gAddresses[12].clockWise = 1050;
     gAddresses[12].counterClockwise= 1800;
     gAddresses[12].Status = 0;
     gAddresses[12].newState = 0;

     gAddresses[13].output = 0;
     gAddresses[13].outputPin = 0;
     gAddresses[13].isDigital = true;
     gAddresses[13].isFlasher = false;
     gAddresses[13].analogValue = 0;
     gAddresses[13].durationMilli = 500;
     gAddresses[13].PCA9685 = 1;
     gAddresses[13].servoAddress = 4;
     gAddresses[13].invertState = 0;
     gAddresses[13].clockWise = 1015;
     gAddresses[13].counterClockwise= 1800;
     gAddresses[13].Status = 0;
     gAddresses[13].newState = 0;

     gAddresses[14].output = 0;
     gAddresses[14].outputPin = 0;
     gAddresses[14].isDigital = true;
     gAddresses[14].isFlasher = false;
     gAddresses[14].analogValue = 0;
     gAddresses[14].durationMilli = 500;
     gAddresses[14].PCA9685 = 1;
     gAddresses[14].servoAddress = 5;
     gAddresses[14].invertState = 0;
     gAddresses[14].clockWise = 500;
     gAddresses[14].counterClockwise= 0;
     gAddresses[14].Status = 0;
     gAddresses[14].newState = 0;

     gAddresses[15].output = 0;
     gAddresses[15].outputPin = 0;
     gAddresses[15].isDigital = true;
     gAddresses[15].isFlasher = false;
     gAddresses[15].analogValue = 250;
     gAddresses[15].durationMilli = 500;
     gAddresses[15].PCA9685 = 1;
     gAddresses[15].servoAddress = 6;
     gAddresses[15].invertState = 0;
     gAddresses[15].clockWise = 1050;
     gAddresses[15].counterClockwise= 1800;
     gAddresses[15].Status = 0;
     gAddresses[15].newState = 0;

     gAddresses[16].output = 0;
     gAddresses[16].outputPin = 0;
     gAddresses[16].isDigital = true;
     gAddresses[16].isFlasher = false;
     gAddresses[16].analogValue = 0;
     gAddresses[16].durationMilli = 500;
     gAddresses[16].PCA9685 = 1;
     gAddresses[16].servoAddress = 7;
     gAddresses[16].invertState = 0;
     gAddresses[16].clockWise = 500;
     gAddresses[16].counterClockwise= 0;
     gAddresses[16].Status = 0;
     gAddresses[16].newState = 0;

     gAddresses[17].output = 0;
     gAddresses[17].outputPin = 0;
     gAddresses[17].isDigital = true;
     gAddresses[17].isFlasher = false;
     gAddresses[17].analogValue = 250;
     gAddresses[17].durationMilli = 500;
     gAddresses[17].PCA9685 = 1;
     gAddresses[17].servoAddress = 8;
     gAddresses[17].invertState = 0;
     gAddresses[17].clockWise = 1050;
     gAddresses[17].counterClockwise= 1800;
     gAddresses[17].Status = 0;
     gAddresses[17].newState = 0;

     gAddresses[18].output = 0;
     gAddresses[18].outputPin = 0;
     gAddresses[18].isDigital = true;
     gAddresses[18].isFlasher = false;
     gAddresses[18].analogValue = 0;
     gAddresses[18].durationMilli = 500;
     gAddresses[18].PCA9685 = 1;
     gAddresses[18].servoAddress = 9;
     gAddresses[18].invertState = 0;
     gAddresses[18].clockWise = 1015;
     gAddresses[18].counterClockwise= 1800;
     gAddresses[18].Status = 0;
     gAddresses[18].newState = 0;

     gAddresses[19].output = 0;
     gAddresses[19].outputPin = 0;
     gAddresses[19].isDigital = true;
     gAddresses[19].isFlasher = false;
     gAddresses[19].analogValue = 0;
     gAddresses[19].durationMilli = 500;
     gAddresses[19].PCA9685 = 1;
     gAddresses[19].servoAddress = 10;
     gAddresses[19].invertState = 0;
     gAddresses[19].clockWise = 500;
     gAddresses[19].counterClockwise= 0;
     gAddresses[19].Status = 0;
     gAddresses[19].newState = 0;

     gAddresses[20].output = 0;
     gAddresses[20].outputPin = 0;
     gAddresses[20].isDigital = true;
     gAddresses[20].isFlasher = false;
     gAddresses[20].analogValue = 250;
     gAddresses[20].durationMilli = 500;
     gAddresses[20].PCA9685 = 1;
     gAddresses[20].servoAddress = 11;
     gAddresses[20].invertState = 0;
     gAddresses[20].clockWise = 1050;
     gAddresses[20].counterClockwise= 1800;
     gAddresses[20].Status = 0;
     gAddresses[20].newState = 0;

     gAddresses[21].output = 0;
     gAddresses[21].outputPin = 0;
     gAddresses[21].isDigital = true;
     gAddresses[21].isFlasher = false;
     gAddresses[21].analogValue = 0;
     gAddresses[21].durationMilli = 500;
     gAddresses[21].PCA9685 = 1;
     gAddresses[21].servoAddress = 12;
     gAddresses[21].invertState = 0;
     gAddresses[21].clockWise = 500;
     gAddresses[21].counterClockwise= 0;
     gAddresses[21].Status = 0;
     gAddresses[21].newState = 0;

     gAddresses[22].output = 0;
     gAddresses[22].outputPin = 0;
     gAddresses[22].isDigital = true;
     gAddresses[22].isFlasher = false;
     gAddresses[22].analogValue = 250;
     gAddresses[22].durationMilli = 500;
     gAddresses[22].PCA9685 = 1;
     gAddresses[22].servoAddress = 13;
     gAddresses[22].invertState = 0;
     gAddresses[22].clockWise = 1050;
     gAddresses[22].counterClockwise= 2300;
     gAddresses[22].Status = 0;
     gAddresses[22].newState = 0;

     gAddresses[23].output = 0;
     gAddresses[23].outputPin = 0;
     gAddresses[23].isDigital = true;
     gAddresses[23].isFlasher = false;
     gAddresses[23].analogValue = 0;
     gAddresses[23].durationMilli = 500;
     gAddresses[23].PCA9685 = 1;
     gAddresses[23].servoAddress = 14;
     gAddresses[23].invertState = 0;
     gAddresses[23].clockWise = 1015;
     gAddresses[23].counterClockwise= 1800;
     gAddresses[23].Status = 0;
     gAddresses[23].newState = 0;

     gAddresses[24].output = 0;
     gAddresses[24].outputPin = 0;
     gAddresses[24].isDigital = true;
     gAddresses[24].isFlasher = false;
     gAddresses[24].analogValue = 0;
     gAddresses[24].durationMilli = 500;
     gAddresses[24].PCA9685 = 1;
     gAddresses[24].servoAddress = 15;
     gAddresses[24].invertState = 0;
     gAddresses[24].clockWise = 500;
     gAddresses[24].counterClockwise= 0;
     gAddresses[24].Status = 0;
     gAddresses[24].newState = 0;

     gAddresses[25].output = 0;
     gAddresses[25].outputPin = 0;
     gAddresses[25].isDigital = true;
     gAddresses[25].isFlasher = false;
     gAddresses[25].analogValue = 250;
     gAddresses[25].durationMilli = 500;
     gAddresses[25].PCA9685 = 1;
     gAddresses[25].servoAddress =16;
     gAddresses[25].invertState = 0;
     gAddresses[25].clockWise = 1050;
     gAddresses[25].counterClockwise= 1800;
     gAddresses[25].Status = 0;
     gAddresses[25].newState = 0;
}


//-------------------------------------------------------------------------------------------------------------
//
// Setup
//

void setup()
{
     
     Serial.begin(CommsSpeed);
     bus.begin(CommsSpeed);
     ConfigureDecoder();
     pwm.begin();
     pwm.setPWMFreq(servo_Freq);  // This is the maximum PWM frequency

     Serial.print("Software Version  ");
     Serial.println(softwareVersion);

    

     // Setup output pins for I/O on the Arduino


     for(int i=0; i<(int)(sizeof(gAddresses)/sizeof(gAddresses[0])); i++)

          {
              
          if (gAddresses[i].PCA9685 == 0)

               {

               if( gAddresses[i].outputPin )

                    {

                    pinMode( gAddresses[i].outputPin, OUTPUT );
                    digitalWrite( gAddresses[i].outputPin, gAddresses[i].output);

                    }

               gAddresses[i].onMilli = 0;
               gAddresses[i].offMilli = 0;

               }

               else if (gAddresses[i].PCA9685 == 1)

               {

               if( gAddresses[i].invertState == 0  )

                    {

                    pwm.writeMicroseconds(i, gAddresses[i].counterClockwise);
                    gAddresses[i].Status = 1;

                    }

               else if( gAddresses[i].invertState == 1  )

                    {

                    pwm.writeMicroseconds(i, gAddresses[i].clockWise);
                    gAddresses[i].Status = 1;

                    }

               }

          }
}

//---------------------------------------------------------------------------------------------------------
//
// Main loop
//

void loop()

{

   cmri.process(); //Call the CMRI process

   for(int i=0; i<(int)(sizeof(gAddresses)/sizeof(gAddresses[0])); i++)

     {
          Serial.print(gAddresses[1].Status);
           Serial.println(gAddresses[1].newState);

     gAddresses[i].newState = (cmri.get_bit(i));
         

     if   ( gAddresses[i].isFlasher and gAddresses[i].Status == 1 )
               
          {
               
          if   (  gAddresses[i].onMilli != 0 and gAddresses[i].onMilli < millis() )
                    
               { 
                         
               if   (gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital == 1)
                         
                    {

                    digitalWrite( gAddresses[i].outputPin, LOW);

                    }
                         
               if(gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital == 0)
                         
                    {

                    analogWrite( gAddresses[i].outputPin, 0);

                    }

               if   (gAddresses[i].PCA9685 == 1)
                         
                    {

                    pwm.writeMicroseconds(gAddresses[i].servoAddress -1, gAddresses[i].counterClockwise);
                         
                    }
                         
               gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
               gAddresses[i].onMilli = 0 ;
               gAddresses[i].output = 0 ;
  
               } 

          else if ( gAddresses[i].offMilli != 0 and gAddresses[i].offMilli < millis() )
                    
               { 
               
               if(gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital == 1)
                         
                    {
                         
                    digitalWrite( gAddresses[i].outputPin, HIGH);
                         
                    }

               if(gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital == 0)
                         
                    {

                    analogWrite( gAddresses[i].outputPin, gAddresses[i].analogValue);

                    }

               if   (gAddresses[i].PCA9685 == 1)
                         
                    {

                    pwm.writeMicroseconds(gAddresses[i].servoAddress -1, gAddresses[i].clockWise);
                         
                    }

               gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;
               gAddresses[i].offMilli = 0 ;
               gAddresses[i].output = 1 ; 
                         
               } 
          }
               

//-----------------------------------------------------------------------------------------------------------------------------------------------
     // Update state for devices connected to the I/O pins of the Arduino
               
               
     if   ( gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital and gAddresses[i].newState == 1 and gAddresses[i].newState != gAddresses[i].Status)
        
          {
          
          digitalWrite( gAddresses[i].outputPin, HIGH);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;

          }    
                         
     else if   (gAddresses[i].PCA9685 == 0 and !gAddresses[i].isDigital and gAddresses[i].newState == 1 and gAddresses[i].newState != gAddresses[i].Status)
                    
          {
                              
          analogWrite( gAddresses[i].outputPin, gAddresses[i].analogValue);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;

          }
          

     if   ( gAddresses[i].PCA9685 == 0 and gAddresses[i].isDigital and gAddresses[i].newState == 0 and gAddresses[i].newState != gAddresses[i].Status)
        
          {
                              
          digitalWrite( gAddresses[i].outputPin, LOW );
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;

          }
                         
     else if   ( gAddresses[i].PCA9685 == 0 and !gAddresses[i].isDigital and gAddresses[i].newState == 0 and gAddresses[i].newState != gAddresses[i].Status)
                    
          {
                              
          analogWrite( gAddresses[i].outputPin, 0);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;

          }
        
//-------------------------------------------------------------------------------------------------------------------------------------------------
     // Update state for devices connected to the PCA9685

     if   (gAddresses[i].PCA9685 == 1 and gAddresses[i].invertState == 0 and gAddresses[i].newState == 1 and gAddresses[i].newState != gAddresses[i].Status )

          {

          pwm.writeMicroseconds( gAddresses[i].servoAddress -1, gAddresses[i].clockWise);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;

          }

          else if   (gAddresses[i].PCA9685 == 1 and gAddresses[i].invertState == 0 and gAddresses[i].newState == 0 and gAddresses[i].newState != gAddresses[i].Status )
                             
          {

          pwm.writeMicroseconds( gAddresses[i].servoAddress -1, gAddresses[i].counterClockwise);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;

          }
                         
     else if   (gAddresses[i].PCA9685 == 1 and gAddresses[i].invertState == 1 and gAddresses[i].newState == 1 and gAddresses[i].newState != gAddresses[i].Status )

          {

          pwm.writeMicroseconds( gAddresses[i].servoAddress -1, gAddresses[i].counterClockwise);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].onMilli = millis() + gAddresses[i].durationMilli;

          }

     else if   ( gAddresses[i].newState == 1 and gAddresses[i].Status == 1 and gAddresses[i].newState == 0 and gAddresses[i].newState != gAddresses[i].Status )
                             
          {

          pwm.writeMicroseconds( gAddresses[i].servoAddress -1, gAddresses[i].clockWise);
          gAddresses[i].Status = gAddresses[i].newState;
          gAddresses[i].offMilli = millis() + gAddresses[i].durationMilli;
                                       
          }

     }

}
