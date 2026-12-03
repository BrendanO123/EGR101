#include <EGR101Lib.h>

// Libraries
#include <Arduino.h>
#include "LowPower.h"
using namespace std;

// Vars
int delaySeconds;

inline double map(double a, double inMin, double inMax, double outMin, double outMax){
    return (a - inMin)/(inMax - inMin) * (outMax - outMin) + outMin;
}
inline double getVoltage(int pin) {
  return map(analogRead(pin), 0.0, 1024.0, 0.0, 5.0);
}
inline void sleep(int seconds){
    //long calibratedSeconds = ((long)seconds * 5 + 3) / 6;
    for(int i = 0; i < (seconds >> 3); i++){
        LowPower.powerDown(SLEEP_8S, ADC_OFF, BOD_OFF);
    }
    for(int i = 0; i < (seconds & 7); i++){
        LowPower.powerDown(SLEEP_1S, ADC_OFF, BOD_OFF);
    }
}
void setup() {
  Serial.begin(9600);
  Serial.println(F("Initialization Started"));
  pinMode(uselessMachineMosfet, OUTPUT);
  digitalWrite(uselessMachineMosfet, LOW);

  pinMode(speakerHigh, OUTPUT);
  pinMode(solenoidMosfet, OUTPUT);
  pinMode(delayPotentMosfet, OUTPUT);

  digitalWrite(solenoidMosfet, LOW);
  digitalWrite(speakerHigh, LOW);

  digitalWrite(delayPotentMosfet, HIGH);
  pinMode(delayDialWiperPin, INPUT);
  //release();
}
void release(){
    digitalWrite(solenoidMosfet, HIGH);
    delay(releaseDurationMillis);
    digitalWrite(solenoidMosfet, LOW);

    tone(speakerHigh, soundFrequency);
    delay(soundDurationMillis);
    noTone(speakerHigh);
}
void loop() {
  Serial.print("Voltage: "); Serial.print(getVoltage(delayDialWiperPin)); Serial.print("; Delay (Minutes): "); Serial.println(EGR101Lib::readDelayConfig());
  Serial.flush();
  delay(100);
  //sleep(EGR101Lib::readDelayConfig());
}