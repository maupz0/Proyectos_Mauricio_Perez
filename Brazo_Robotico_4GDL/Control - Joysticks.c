#include <Servo.h>
#include <Stepper.h>

int PPR = 2048;
int s1_speed = 10;
Stepper s1(PPR, 8, 10, 9, 11);
Servo s2, s3, s4, s5;

int repetir = 0;
int ser1, ser2, ser3, ser4;
int antes1 = 0, antes2 = 0, antes3 = 0, antes4 = 0;

// Config de Joystick 1
int Xpin1 = A0;
int Ypin1 = A1;
int btn1 = 2;
int Xval1, Yval1, btnVal1;
int stepperVal;

// Config Joystick 2
int Xpin2 = A2;
int Ypin2 = A3;
int btn2 = 3;
int Xval2, Yval2, btnVal2;
int estadoGarra = false;

int estados[5][5];
int veces_llamada = 0;
int led = 1;

void setup() {
  // Led
  pinMode(A4, OUTPUT);
  
  // Joystick 1
  pinMode(Xpin1, INPUT);
  pinMode(Ypin1, INPUT);
  pinMode(btn1, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(btn1), cambiarGarra, FALLING);
  
  // Joystick 2
  pinMode(Xpin2, INPUT);
  pinMode(Ypin2, INPUT);
  pinMode(btn2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(btn2), rutinas, FALLING);
  
  // Servos y Stepper
  s1.setSpeed(s1_speed);
  delay(600);
  s2.attach(4);
  s2.write(90);
  delay(600);
  s3.attach(5);
  s3.write(90);
  delay(600);
  s4.attach(6);
  s4.write(0);
  delay(600);
  s5.attach(7);
  s5.write(90);
  
  Serial.begin(9600);
}

void loop() {
  // Lectura Joystick 1
  Xval1 = analogRead(Xpin1);
  delay(10);
  Yval1 = analogRead(Ypin1);
  delay(10);
  
  // Lectura Joystick 2
  Xval2 = analogRead(Xpin2);
  delay(10);
  Yval2 = analogRead(Ypin2);
  delay(10);
  
  // Escribir Variables de joystick en servos y stepper
  // Stepper
  if (Xval1 > 511) {
    ser1 = map(Xval1, 511, 1023, 0, -100);
  } else if (Xval1 < 511) {
    ser1 = map(Xval1, 511, 0, 0, 100);
  }
  
  // Servo 2
  if (Yval1 > 511) {
    if (antes2 > -1 && antes2 < 181) {
      ser2 = map(Yval1, 511, 1023, 0, 20);
    }
  } else if (Yval1 < 511) {
    if (antes2 > -1 && antes2 < 181) {
      ser2 = map(Yval1, 511, 0, 0, -20);
    }
  }
  
  // Servo 3
  if (Yval2 > 511) {
    if (antes3 > -1 && antes3 < 181) {
      ser3 = map(Yval2, 511, 1023, 0, -20);
    }
  } else if (Yval2 < 511) {
    if (antes3 > -1 && antes3 < 181) {
      ser3 = map(Yval2, 511, 0, 0, 20);
    }
  }
  
  // Servo 4
  if (Xval2 > 511) {
    if (antes4 > -1 && antes4 < 140) {
      ser4 = map(Xval2, 511, 1023, 0, 20);
    }
  } else if (Xval2 < 511) {
    if (antes4 > -1 && antes4 < 140) {
      ser4 = map(Xval2, 511, 0, 0, -20);
    }
  }
  
  // Delimitar decrementos e incrementos
  // Servo 2
  if ((antes2 + ser2) > -1 && (antes2 + ser2) < 181) {
    antes2 = antes2 + ser2;
  }
  
  // Servo 3
  if ((antes3 + ser3) > -1 && (antes3 + ser3) < 181) {
    antes3 = antes3 + ser3;
  }
  
  // Servo 4
  if ((antes4 + ser4) > -1 && (antes4 + ser4) < 140) {
    antes4 = antes4 + ser4;
  }
  
  if ((stepperVal + ser1) > -2400 && (stepperVal + ser1) < 2048) {
    stepperVal = stepperVal + ser1;
  }
  
  // Escribir en Servos y Stepper
  if (ser1 > -2000 && ser1 < 2049) {
    s1.step(ser1);
  }
  
  s2.write(antes2);
  s3.write(antes3);
  s4.write(antes4);
  
  if (estadoGarra == false) {
    s5.write(0);
  } else if (estadoGarra == true) {
    s5.write(90);
  }
  
  // Repetición de rutinas cíclicas
  if (repetir == 1) {
    ciclicas();
    repetir = 0;
  }
}

void cambiarGarra() {
  estadoGarra = !estadoGarra;
}

void rutinas() {
  repetir = 1;
}

void ciclicas() {
  // Si se presiona el botón del segundo joystick
  if (repetir == 1) {
    if (veces_llamada < 5) {
      for (int i = 0; i < led; i++) {
        digitalWrite(A4, HIGH);
        delay(300);
        digitalWrite(A4, LOW);
        delay(300);
      }
      guardarEstados(stepperVal, antes2, antes3, antes4, estadoGarra, veces_llamada);
    } else if (veces_llamada == 5) { // Si el número de estados es 5 repetir rutinas
      digitalWrite(A4, HIGH);
      delay(600);
      digitalWrite(A4, LOW);
      repetir_estados();
    }
    led += 1;
    veces_llamada += 1;
    delay(300);
  }
}

int guardarEstados(int servo1, int servo2, int servo3, int servo4, int servo5, int contador) {
  estados[contador][0] = servo1;
  estados[contador][1] = servo2;
  estados[contador][2] = servo3;
  estados[contador][3] = servo4;
  estados[contador][4] = servo5;
  
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      Serial.print(estados[i][j]);
      Serial.print("-");
      delay(300);
    }
    Serial.print("\n");
  }
}

void repetir_estados() {
  for (int i = 0; i < 5; i++) {
    if (((estados[i][0]) + (stepperVal)) > ((estados[i][0]) - (stepperVal))) {
      s1.step((estados[i][0]) - (stepperVal));
    } else {
      s1.step((estados[i][0]) + (stepperVal));
    }
    
    s2.write(estados[i][1]);
    delay(600);
    s3.write(estados[i][2]);
    delay(600);
    s4.write(estados[i][3]);
    delay(600);
    
    if (estados[i][4] == 0) {
      s5.write(0);
    } else {
      s5.write(55);
    }
    delay(300);
  }
}