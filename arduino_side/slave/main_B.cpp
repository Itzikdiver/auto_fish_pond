#include <Arduino.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include <RH_ASK.h>
#include <SPI.h> // Not actually used but needed to compile
#include <Wire.h>
#include <VL53L1X.h>
#include <IRremote.hpp>
#include <stdbool.h>

#define feed_command 16 //IR number for feeding, this number can change according to the remote you are using.
#define drop_water 10 //IR number for WaterDrop, this number can change according to the remote you are using.

// Declare function so I could use it whatever I want in the code procedure.
void buzzerWarning();
void sendMessage(char message);
void ultrasonic(int arg);
void lidar_meas();
void RF_send(int val);

int receiver_pin = 7;

IRrecv receiver(receiver_pin);
decode_results results;
RH_ASK RF_receiver;
RH_ASK RF_transmitter;
VL53L1X LiDAR; //LiDAR measure object

long duration;
double distance;
int criticalDist = 90;
uint8_t buf[2];
uint8_t buflen = sizeof(buf);
// pins list
int trigPin1 = 5;
int echoPin1 = 6;

int buzzerPin1 = 13;

void setup() {
    Serial.begin(9600);
    Wire.begin(9600);
    Wire.setClock(400000);
    pinMode(trigPin1, OUTPUT);

    // Sets the echoPin as an Input
    pinMode(echoPin1, INPUT);
    receiver.enableIRIn();
    
    // attach buzzer
    pinMode(buzzerPin1, OUTPUT);
    LiDAR.setTimeout(500);
  if (!LiDAR.init())
  {
    Serial.println("Failed to detect and initialize sensor!");
    while (1);
  }
    LiDAR.setDistanceMode(VL53L1X::Long);
    LiDAR.setMeasurementTimingBudget(50000);
    LiDAR.startContinuous(50);
}

void loop()
{   
    // Listening for packets from master raspberry-Pi
    if (RF_receiver.recv(buf, &buflen)) // Non-blocking
    {
        Serial.println((char*)buf);
        sendMessage((char)buf);
    }  
    
    if (receiver.decode()) // receive IR code from remote.
    {
        unsigned int command = (results.value, HEX);
        Serial.println(command);
        switch (command){ 
            case feed_command:
                sendMessage('0');
                break;
            case drop_water:
                sendMessage('1');
                break;
            }
    receiver.resume();
    }

    // communications between the arduino boards via UART.
    if (Serial.available() > 0) {// (Serial.available() > 0) { // If there's data available to read
            char receivedChar = Serial.read(); // Read the incoming character
            Serial.print("Received: ");
            Serial.println(receivedChar); // Print the received character
            switch (receivedChar){ 
                case 'A_is_Ok':
                RF_send('A_ok');
                break;
            }

    ultrasonic(2);
    delay(1000);
    lidar_meas();
    delay(1000);
    }
}

void buzzerWarning()
{
    int j = 0;
    while (j < 1)
    {
        tone(buzzerPin1, 1000); // Send 1KHz sound signal to buzzer 1
        delay(1000);            // for 1 sec
        noTone(buzzerPin1);     // Stop sound
        delay(500);
        j++;
    }
}

void sendMessage(char message)
{   
    int value = atoi((char*)message);
    Serial.println(value);
    if (value == 3) // if Communication is required, send a message with Ok response.
        RF_send('Ok');
}

// This function sends a message to the master raspberry-pi
void RF_send(int val)
{
    char message[2];
    sprintf(message, "%d", val);
    RF_transmitter.send((uint8_t *)message, strlen(message));
    RF_transmitter.waitPacketSent();
}

void ultrasonic(int arg)
{   
    char str[32];
    
    digitalWrite(trigPin1, LOW);
    delayMicroseconds(2);
    
    // Sets the trigPin on HIGH state for 10 micro seconds
    digitalWrite(trigPin1, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin1, LOW);
    
    // Reads the echoPin, returns the sound wave travel time in microseconds
    duration = pulseIn(echoPin1, HIGH);
    
    // Calculating the distance
    distance = duration * 0.034 / 2;
    sprintf(str, "Distance FOR module %d: %f ", arg, distance);
    Serial.println(distance);
    
    if (distance < criticalDist)
    {
        buzzerWarning();
        Serial.println("Too close");
    }
}

void lidar_meas()
{   
    Serial.println(LiDAR.read());
    if (LiDAR.read() > 160)
        Serial.println("Need to refill the food");
        RF_send('Food_empty');
}