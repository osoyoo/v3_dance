/*  ___   ___  ___  _   _  ___   ___   ____ ___  ____  
 * / _ \ /___)/ _ \| | | |/ _ \ / _ \ / ___) _ \|    \ 
 *| |_| |___ | |_| | |_| | |_| | |_| ( (__| |_| | | | |
 * \___/(___/ \___/ \__  |\___/ \___(_)____)___/|_|_|_|
 *                  (____/ 
 * Osoyoo Wifi Arduino Robot Car project
 * USe WI-FI UDP protocol to control  multiple V3.0 robot car dancing together
 * tutorial url: https://osoyoo.com/?p=61277
 */
const char* WIFI_SSID = "***";     //replace *** with your wifi ssid
const char* WIFI_PASSWORD = "***"; //replace *** with your wifi password
#include "SoftwareSerial.h"
#include <Wire.h>
#include <MPU6050_light.h>
#define SOFT_RX 4    // Softserial RX port
#define SOFT_TX 5    //Softserial TX port
SoftwareSerial Serial1(SOFT_RX, SOFT_TX); // RX, TX (D4, D5)
//MPU6050 sensor object
MPU6050 mpu(Wire);
//Define L298N Dual H-Bridge Motor Controller Pins
#define RightDirectPin1  12    //Right Motor direction pin 1 to MODEL-X IN1 grey
#define RightDirectPin2  11    //Right Motor direction pin 1 to MODEL-X IN2 yellow
#define speedPinL 6    //Left PWM pin connect MODEL-X ENB brown
#define LeftDirectPin1  7    //Left Motor direction pin 1 to MODEL-X IN3 green
#define LeftDirectPin2  8   //Left Motor direction pin 1 to MODEL-X IN4 white
#define speedPinR 9    // RIGHT PWM pin connect MODEL-X ENA blue
#define SPEED 150  
#define TURN_SPEED 220  
enum DS
{
  MANUAL_DRIVE,
  AUTO_DRIVE_LF, //line follow
  AUTO_DRIVE_UO  //ultrasonic obstruction
}Drive_Status=MANUAL_DRIVE;

enum DN
{ 
  GO_ADVANCE, 
  GO_LEFT, 
  GO_RIGHT,
  GO_BACK,
  STOP_STOP,
  DEF
}Drive_Num=DEF;
String WorkMode="?";
void go_Advance(int l_speed=SPEED,int r_speed=SPEED)  //Forward
{
  digitalWrite(RightDirectPin1, HIGH);
  digitalWrite(RightDirectPin2,LOW);
  digitalWrite(LeftDirectPin1,HIGH);
  digitalWrite(LeftDirectPin2,LOW);
  set_Motorspeed(l_speed,r_speed);
}
void turn_left(int l_speed=TURN_SPEED,int r_speed=TURN_SPEED)  //Turn left
{
  digitalWrite(RightDirectPin1, HIGH);
  digitalWrite(RightDirectPin2,LOW);
  digitalWrite(LeftDirectPin1,LOW);
  digitalWrite(LeftDirectPin2,HIGH);
  set_Motorspeed(l_speed,r_speed);
}
void turn_right(int l_speed=TURN_SPEED,int r_speed=TURN_SPEED)  //Turn right
{
  digitalWrite(RightDirectPin1, LOW);
  digitalWrite(RightDirectPin2,HIGH);
  digitalWrite(LeftDirectPin1,HIGH);
  digitalWrite(LeftDirectPin2,LOW);
  set_Motorspeed(l_speed,r_speed);
}
void go_Back(int l_speed=SPEED,int r_speed=SPEED)  //Reverse
{
  digitalWrite(RightDirectPin1, LOW);
  digitalWrite(RightDirectPin2,HIGH);
  digitalWrite(LeftDirectPin1,LOW);
  digitalWrite(LeftDirectPin2,HIGH);
  set_Motorspeed(l_speed,r_speed);
}
void stop_Stop()    //Stop
{
  digitalWrite(RightDirectPin1, LOW);
  digitalWrite(RightDirectPin2,LOW);
  digitalWrite(LeftDirectPin1,LOW);
  digitalWrite(LeftDirectPin2,LOW);
  set_Motorspeed(0,0);
}

void set_Motorspeed(int SPEED_L,int SPEED_R)
{
  analogWrite(speedPinL,SPEED_L);
  analogWrite(speedPinR,SPEED_R);
}

// Normalize angle difference to -180 to 180 range
float normalizeAngle(float angle) {
  while (angle > 180) angle -= 360;
  while (angle < -180) angle += 360;
  return angle;
}

// Turn left exactly 90 degrees using MPU6050
void turn_left_90()
{
  mpu.update();
  float startAngle = mpu.getAngleZ();
  Serial.print("Start angle: ");
  Serial.println(startAngle);

  unsigned long startTime = millis();
  float totalTurned = 0;

  // Start turning left
  turn_left(TURN_SPEED, TURN_SPEED);

  // Keep turning until we reach 90 degrees
  while(true) {
    mpu.update();
    float currentAngle = mpu.getAngleZ();

    // Calculate angle difference with proper wrapping
    float angleDiff = normalizeAngle(currentAngle - startAngle);
    totalTurned = angleDiff;

    Serial.print("Current: ");
    Serial.print(currentAngle);
    Serial.print(" Turned: ");
    Serial.println(totalTurned);

    // Check if we've turned 90 degrees (target is positive for left turn)
    if(totalTurned >= 43.0) {
      Serial.println("90 degree left turn complete!");
      break;
    }

    // Safety timeout after 5 seconds
    if(millis() - startTime > 5000) {
      Serial.println("Turn timeout!");
      break;
    }

    delay(10);
  }

  // Stop the turn
  stop_Stop();
  delay(200); // Small delay to stabilize
}

// Turn right exactly 90 degrees using MPU6050
void turn_right_90()
{
  mpu.update();
  float startAngle = mpu.getAngleZ();
  Serial.print("Start angle: ");
  Serial.println(startAngle);

  unsigned long startTime = millis();
  float totalTurned = 0;

  // Start turning right
  turn_right(TURN_SPEED, TURN_SPEED);

  // Keep turning until we reach 90 degrees
  while(true) {
    mpu.update();
    float currentAngle = mpu.getAngleZ();

    // Calculate angle difference with proper wrapping
    float angleDiff = normalizeAngle(currentAngle - startAngle);
    totalTurned = angleDiff;

    Serial.print("Current: ");
    Serial.print(currentAngle);
    Serial.print(" Turned: ");
    Serial.println(totalTurned);

    // Check if we've turned -90 degrees (target is negative for right turn)
    if(totalTurned <= -43.0) {
      Serial.println("90 degree right turn complete!");
      break;
    }

    // Safety timeout after 5 seconds
    if(millis() - startTime > 5000) {
      Serial.println("Turn timeout!");
      break;
    }

    delay(10);
  }

  // Stop the turn
  stop_Stop();
  delay(200); // Small delay to stabilize
}

void do_Drive_Tick()
{

  if(Drive_Status == MANUAL_DRIVE)
  {
    switch (Drive_Num) 
    {
      case GO_ADVANCE:
          go_Advance();
          delay(1000);
          stop_Stop();
          delay(200);
          break;
      case GO_LEFT: 
         // turn_left();
          break;
      case GO_RIGHT:  
        //  turn_right();
          break;
      case GO_BACK: 

          break;
      case STOP_STOP: 
          stop_Stop();
          break;
      default:
          break;
    }
  }
}

const int UDP_PORT = 8888;

void setup() {
  pinMode(RightDirectPin1, OUTPUT); 
  pinMode(RightDirectPin2, OUTPUT); 
  pinMode(speedPinL, OUTPUT);  
  pinMode(LeftDirectPin1, OUTPUT);
  pinMode(LeftDirectPin2, OUTPUT); 
  pinMode(speedPinR, OUTPUT); 
  stop_Stop();//stop move
  // Initialize Serial Monitor
  Serial.begin(9600);
  Serial.println("Initializing...");

  // Initialize MPU6050
  Wire.begin();
  byte status = mpu.begin();
  Serial.print("MPU6050 status: ");
  Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050

  Serial.println("Calculating offsets, do not move MPU6050");
  delay(1000);
  mpu.calcOffsets(); // gyro and accelero
  Serial.println("MPU6050 ready!");

  // Start communication with ESP32 at default baud rate 115200
  Serial1.begin(115200);
  delay(1000);

  // Step 1: Test AT communication
 // Serial.println("Testing AT connection...");
  sendATCommand("AT", 1000);

  // Step 2: Change baud rate to 9600
 // Serial.println("Changing baud rate to 9600...");
  sendATCommand("AT+UART_CUR=9600,8,1,0,0", 2000);
  Serial1.flush();
  // Switch Arduino side to 9600 baud
  Serial1.end();
  delay(500);
  Serial1.begin(9600);
  delay(500);
  sendATCommand("AT+BLEINIT=0", 2000);

  // Step 3: Test communication at new baud rate
 // Serial.println("Testing new baud rate...");
  sendATCommand("AT", 1000);

  // Step 4: Set WiFi mode to Station
 // Serial.println("Setting WiFi mode to Station...");
  sendATCommand("AT+CWMODE=1", 2000);

  // Step 5: Connect to WiFi
  //Serial.print("Connecting to WiFi: ");
  //Serial.println(WIFI_SSID);
  String connectCmd = "AT+CWJAP=\"" + String(WIFI_SSID) + "\",\"" + String(WIFI_PASSWORD) + "\"";
  sendATCommand(connectCmd, 10000); // WiFi connection may take longer

  // Step 6: Get IP address
  Serial.println("Getting IP address...");
  sendATCommand("AT+CIFSR", 2000);

  // Step 7: Enable multiple connections
  //Serial.println("Enabling multiple connections...");
  sendATCommand("AT+CIPMUX=1", 2000);

  // Step 8: Start UDP server on port 8888
  startUDPServer();
}

void loop() {
  // Update MPU6050 sensor data
  mpu.update();

  // Check if data is available from ESP32
  if (Serial1.available()) {
    // Read all available characters
    String response = "";
    unsigned long startTime = millis();

    // Collect data for up to 100ms
    while (millis() - startTime < 100) {
      while (Serial1.available()) {
        char c = Serial1.read();
        response += c;
        startTime = millis(); // Reset timer when data arrives
      }
    }

    // Parse UDP messages
    if (response.length() > 0) {
      // Parse all UDP messages (format: +IPD,0,5:ST=46)
      int searchStart = 0;
      while (true) {
        int ipdIndex = response.indexOf("+IPD", searchStart);
        if (ipdIndex < 0) {
          break; // No more messages
        }

        // Find the colon after this +IPD
        int colonIndex = response.indexOf(':', ipdIndex);
        if (colonIndex >= 0) {
          // Extract message after the colon until newline
          String message = "";
          for (int i = colonIndex + 1; i < response.length(); i++) {
            char c = response.charAt(i);
            // Stop at newline or carriage return
            if (c == '\r' || c == '\n') {
              break;
            }
            message += c;
          }

          if (message.length() > 0) {
            Serial.print("MSG: ");
            Serial.println(message);
            switch (message[0]) {  // Serial control instructions
              case 'A':
                Drive_Status = MANUAL_DRIVE;
                Drive_Num = STOP_STOP;
                WorkMode = "GO_ADVANCE";
                go_Advance();
                delay(1000);
                stop_Stop();
                delay(200);
                break;
              case 'L':
                // Execute 90-degree left turn immediately
                Serial.println("Turning left 90 degrees...");
                turn_left_90();
                Drive_Status = MANUAL_DRIVE;
                Drive_Num = STOP_STOP;
                WorkMode = "TURN_LEFT_90_DONE";
                break;
              case 'R':
                // Execute 90-degree right turn immediately
                Serial.println("Turning right 90 degrees...");
                turn_right_90();
                Drive_Status = MANUAL_DRIVE;
                Drive_Num = STOP_STOP;
                WorkMode = "TURN_RIGHT_90_DONE";
                break;
              case 'B':
                Drive_Status = MANUAL_DRIVE;
                Drive_Num = STOP_STOP;
                WorkMode = "GO_BACK";
                go_Back();
                delay(1000);
                stop_Stop();
                delay(200);
                break;
              case 'E':
                Drive_Status = MANUAL_DRIVE;
                Drive_Num = STOP_STOP;
                WorkMode = "STOP_STOP";
                break;
              default:
                break;
            }  // END OF ACTION SWITCH
          }
          // Move search position past this message
          searchStart = colonIndex + message.length() + 1;
        } else {
          break;
        }
      }
      if (response.indexOf("+IPD") >= 0) {
        Serial.println();
      }

      // Check if UDP connection was closed (happens with empty packets)
      if (response.indexOf("0,CLOSED") >= 0) {
        delay(1000);
        startUDPServer();
      }
    }
  }
  do_Drive_Tick();
  // Small delay to prevent overwhelming the serial buffer
  delay(10);
}

// Function to send AT command and wait for response
void sendATCommand(String command, int timeout) {
  // Clear any existing data in buffer
  while (Serial1.available()) {
    Serial1.read();
  }

  // Send command
  Serial1.println(command);

  // Wait for response
  unsigned long startTime = millis();
  String response = "";

  while (millis() - startTime < timeout) {
    while (Serial1.available()) {
      char c = Serial1.read();
      response += c;
    }

    // Check if we got OK or ERROR
    if (response.indexOf("OK") >= 0 || response.indexOf("ERROR") >= 0) {
      break;
    }
  }

  // Extract and print IP address from CIFSR response
  if (command.indexOf("AT+CIFSR") >= 0) {
    int staipIdx = response.indexOf("+CIFSR:STAIP,\"");
    if (staipIdx >= 0) {
      int startIdx = staipIdx + 14; // Length of "+CIFSR:STAIP,\""
      int endIdx = response.indexOf("\"", startIdx);
      if (endIdx > startIdx) {
        String ipAddress = response.substring(startIdx, endIdx);
        Serial.print("IP Address,\"");
        Serial.print(ipAddress);
        Serial.println("\"");
        Serial.println("Your car is ready to go!");
      }
    }
  }
  delay(500);
}

// Function to start UDP server
void startUDPServer() {
  // Mode 2: UDP will automatically change remote IP/port when receiving data
  String udpCmd = "AT+CIPSTART=0,\"UDP\",\"0.0.0.0\"," + String(UDP_PORT) + "," + String(UDP_PORT) + ",2";
  sendATCommand(udpCmd, 3000);
}