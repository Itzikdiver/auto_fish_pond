#include <Arduino.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include <Time.h>
#include <Wire.h>
#include <DS1307RTC.h>
#include <Stepper.h>
#include <SPI.h> // Not actually used but needed to compile
#include <Servo.h>
#include <stdbool.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// Declare function so I could use it whatever I want in the code procedure.
void buzzerWarning();
void feed();
void sendMessage(const char * message);
void waterDrop(int drop);
bool time_read(int hours, int minute_rcv);
void move_stepper(int steps);
bool temperature();
void ultrasonic(int arg);
void floatControl();

Servo upServo; // Declaration on 2 servo motors
Servo downServo;
Stepper myStepper(200, 9, 10, 11, 12);

char t[32];
char d[32];
int morning_hour = 06;
int morning_minute = 00;
int counter =0;
int feedTime = 5000; // delay time between motor pulses
bool skipMeal = false;
int defPos = 0; // default position
int feedPos = 90; // feeding position while the system feeding the fish
int errorCounter = 0;
int floatState = 1;
long duration;
double distance;
int criticalDist = 90;
int trigPin1 = 5;
int echoPin1 = 6;

// Temperature variables
int temp_pin = 2;
float low_temp = 16.0, high_temp = 35.0, celsius;
OneWire oneWire(temp_pin);
DallasTemperature tempSens;

// Stepper variables
int steppet_speed = 10, stepper_steps = 50;


// pins list
int upServoPin = 3;
int downServoPin = 4;
int buzzerPin1 = 13;
int floatPin = A1;
int relayPin = 7;
// int floatState = 1;

void setup() {
    Serial.begin(9600);
    Wire.begin(9600);

    //attach the motors to pins on arduino.
    upServo.attach(upServoPin);
    downServo.attach(downServoPin);

    pinMode(trigPin1, OUTPUT);

    // Sets the echoPin as an Input
    pinMode(echoPin1, INPUT);

    // define float operation
    pinMode(floatPin, INPUT_PULLUP);
    pinMode(relayPin, OUTPUT);

    // attach buzzer
    pinMode(buzzerPin1, OUTPUT);

    //initial motors position on default angle.
    upServo.write(defPos);
    downServo.write(defPos);

    setSyncProvider(RTC.get);   // the function to get the time from the RTC

    if (timeStatus() != timeSet) // debug for RTC module
        Serial.println("Unable to sync with the RTC");
    else
        Serial.println("RTC has set the system time");
}

void loop()
{   
    //printing Time and Date in serial port.
    sprintf(t, "%02d:%02d:%02d", hour(), minute(), second()); // Define "t" as time string.
    sprintf(d, "%02d/%02d/%02d", day(), month(), year()); // Define "d" as date string.
    Serial.println(d);
    Serial.println(t);

    if (counter == 10)
        counter = 0;
        
    if (time_read(morning_hour + counter, morning_minute) && !skipMeal) {
        if (temperature()){
            feed();
            counter++;
        }
        else{
            counter++;
            skipMeal = false;
        }
    }
    
    if (Serial.available() > 0) {// (Serial.available() > 0) { // If there's data available to read
        char receivedChar = Serial.read(); // Read the incoming character
        Serial.print("Received: ");
        Serial.println(receivedChar); // Print the received character
        switch (receivedChar){ 
        case '0':
            feed();
            skipMeal = true;
        case '1':
        // Drop wawter for 10 seconds
            waterDrop(1);
            delay(10*1000);
            waterDrop(0);
            break;
        case '2':
            buzzerWarning();
            break;
        case '3':
            sendMessage('A_is_Ok');
            break;
        case '4':
            move_stepper(stepper_steps);
            delay(1000);
            move_stepper(-stepper_steps);
            break;
        }
    }

    move_stepper(stepper_steps);
    delay(1000);
    ultrasonic(1);
    move_stepper(-stepper_steps);
    delay(1000);
    floatControl();
}

void feed()
{
    Serial.println("Feeding...");
    //This function do the feeding procedure. 
    Serial.print(skipMeal);
    upServo.write(feedPos);//open the first gate from hooper to the pipe.
    delay(feedTime);
    upServo.write(defPos);//pipe closed and food is waiting to drop. 
    delay(feedTime);
    downServo.write(feedPos);//The second gate opening and food fall to the pond.
    delay(feedTime);
    downServo.write(defPos);//the second gate return to default position.
}

void buzzerWarning()
{
    int j = 0;
    while (j < 5)
    {
        tone(buzzerPin1, 1000); // Send 1KHz sound signal to buzzer 1
        // tone(buzzerPin2, 1000); // Send 1KHz sound signal to buzzer 2
        delay(1000);            // for 1 sec
        noTone(buzzerPin1);     // Stop sound
        // noTone(buzzerPin2);     // Stop sound
        delay(500);
        j++;
    }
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

void floatControl()
{
    floatState = digitalRead(floatPin);
    if (floatState == HIGH){
        waterDrop(1);
        Serial.println("Water too high");
    }
    else {
        waterDrop(0);
    }
}

void sendMessage(char message)
{
    Serial.println('A');
}

void waterDrop(int drop)
{
    digitalWrite(relayPin, drop);
}

void move_stepper(int steps)
{
    myStepper.setSpeed(steppet_speed);
    myStepper.step(steps);
}

bool time_read(int hours, int minute_rcv)
{
    if ((hour() == hours) && (minute() == minute_rcv) && (hour() < 17) && hour() >= 06)
        return true;
    else return false;
}

bool temperature()
{
    float avg =0.0;
    for (int i=0; i<10; i++){
        tempSens.requestTemperatures(); // send the command to get temperatures
        celsius = tempSens.getTempCByIndex(0); // Reading the first byte in the array in the sent data.
        avg = avg + celsius;
		}
    avg = avg / 10;
    Serial.println(celsius);
    if (avg < high_temp && avg > low_temp)
        return true;
    else return false;
}
