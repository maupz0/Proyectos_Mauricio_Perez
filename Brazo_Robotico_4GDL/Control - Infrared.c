#include <IRremote.h>
#include <Servo.h>
#include <Stepper.h>

unsigned long btnEncender = 4177509140;
unsigned long btnB = 4077515200;
unsigned long btnC = 3877175000;

int RECV_PIN = 2;
decode_results results;
int PPR = 2048;
int s1_speed = 10;
Stepper s1(PPR, 8, 10, 9, 11);
Servo s2, s3, s4, s5;
unsigned long keycode;

IRrecv irReceiver(RECV_PIN);

void setup() {
  irReceiver.enableIRIn();
  
  // Servos y Stepper
  s1.setSpeed(s1_speed);
  s2.attach(4);
  s2.write(0);
  s3.attach(5);
  s3.write(0);
  s4.attach(6);
  s4.write(0);
  s5.attach(7);
  s5.write(0);
  
  Serial.begin(9600);
}

void loop() {
  if (irReceiver.decode(&results)) {
    keycode = results.value;
    Serial.println(keycode);
    
    if (keycode == btnEncender) {
      s1.setSpeed(s1_speed);
      s2.write(90);
      s3.write(90);
      s4.write(45);
      s5.write(90);
    }
    
    if (keycode == btnB) {
      s1.setSpeed(s1_speed);
      s2.write(45);
      s3.write(45);
      s4.write(90);
      s5.write(45);
    }
    
    if (keycode == btnC) {
      s1.setSpeed(s1_speed);
      s2.write(0);
      s3.write(0);
      s4.write(0);
      s5.write(0);
    }
    
    irReceiver.resume();
  }
}