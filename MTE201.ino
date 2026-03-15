// libraries
#include <Stepper.h>
#include <Wire.h>
#include <Adafruit_APDS9960.h>

// variable declaration
volatile long encoderTicks = 0; // volatile keyword since latest value of encoder is desired

// distance calculation variables
const float wheelDiameter = 30.62;
const float ticksPerRevolution = 513;
float mmPerTick = (PI*wheelDiameter)/ticksPerRevolution;

// stepper motor initialization
const int stepsPerRevolution = 200;
Stepper stepper(stepsPerRevolution, 8, 10, 9, 11);

// light sensor initialization
Adafruit_APDS9960 lightSensor;
const int threshold = 80;
uint16_t r, g, b, c;

// 1: infintely run motor, conveyor belt always moving

void encoderISR() {
    encoderTicks++;
}

void setup() {
  stepper.setSpeed(30); // rev per minute

  pinMode(2, INPUT);
  attachInterrupt(digitalPinToInterrupt(2), encoderISR, RISING);

  lightSensor.begin();
  lightSensor.enableColor(true); // turns color sensing on

  Serial.begin(9600);
}

// 2: whileloop for light sensor, once absence of light detected, stop whileloop. start encoder ticks.
void loop() {
    stepper.step(1); // spin clockwise
    if (lightSensor.colorDataReady()){
        lightSensor.getColorData(&r,&g,&b,&c);
    if (c < threshold) {
        encoderTicks = 0;
        while (c < threshold) {
            if (lightSensor.colorDataReady()){
                lightSensor.getColorData(&r,&g,&b,&c);
            }
        }
        float measurement = encoderTicks * mmPerTick;
    
        Serial.print("Dimension: ");
        Serial.print(measurement);
        Serial.print(" mm");
        } 
    }
}