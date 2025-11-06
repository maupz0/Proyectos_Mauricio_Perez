// Homing Robot F
#include <Servo.h>
#include <Stepper.h>

int PPR = 2048;
Stepper s1(PPR, 8, 10, 9, 11);

const double pi = 3.1416;
const double l2 = 67;  // ->n2_3;
const double l3 = 98;  // ->n3_5

float q1_0 = 0, q2_0 = 90, q3_0 = 0, q4_0 = 0, q5_0 = 0;
float x = 0;
float y = 0;
float z = 40;
float q1, q2, q3;

Servo s2, s3, s4, s5;
int s1_speed = 20;
bool calculate_point = true;
bool read_points = true;
float theta = 0;
float q1_a = 0, q2_a = 90, q3_a = 90;

void setup() {
  s1.setSpeed(s1_speed);
  delay(600);
  
  s2.attach(4);
  s2.write(q2_0);
  delay(600);
  
  s3.attach(5);
  s3.write(90);
  delay(600);
  
  s4.attach(6);
  s4.write(q4_0);
  delay(600);
  
  s5.attach(7);
  s5.write(90);
  
  Serial.begin(9600);
}

void loop() {
  circle();
  q();
  Mq1();
  Mq2();
  Mq3();
  delay(5);
}

void circle() {
  const float c1 = 0;
  const float c2 = 130;
  const float r = 40;
  
  if (theta <= (2 * pi)) {
    x = c1 + r * cos(theta);
    y = c2 + r * sin(theta);
    theta += 0.01;
  } else {
    // read_points = false;
    theta = 0;
  }
}

void Mq1() {
  if ((q1_0 < q1) && (q2_0 == q2) && (q3_0 == q3)) {
    calculate_point = !calculate_point;
  }
  
  if (q1_0 < q1) {
    if (q1_a < q1) {
      s1.step(4.5);  // 5.68
      q1_a += 3;
    } else {
      q1_a = q1;
      q1_0 = q1;
    }
  }
}

void Mq2() {
  if (q2_0 < q2) {
    if (q2_a < q2) {
      s2.write(q2_a);
      q2_a += 3;
    }
  } else {
    q2_a = q2;
    q2_0 = q2;
  }
}

void Mq3() {
  if (q3_0 < q3) {
    if (q3_a < q3) {
      s3.write(q3_a);
      q3_a += 3;
    }
  }
}

void q() {
  if (calculate_point) {
    calculate_point = !calculate_point;
    
    // Joint variable constants ---
    float px = x;
    float py = y;
    float pz = z - 40.5;
    const float l1 = 70.5, l3 = 135.3853;
    float ux, uy, uz, vx, vy, vz, b, d4;
    
    // Joint variable q1:
    ux = 0;
    uy = 1;
    vx = px;
    vy = py;
    int ds = sign(ux * vy - uy * vx);
    q1 = ds * acos((ux * vx + uy * vy) / (sqrt(pow(ux, 2) + pow(uy, 2)) * sqrt(pow(vx, 2) + pow(vy, 2))));
    
    // Joint variable q3:
    float a = sqrt(pow(px, 2) + pow(py, 2) + pow(pz, 2));
    if ((a > abs(l1 - l2)) && (a < (l1 + l2))) {
      q3 = PI / 2 - acos((pow(a, 2) - pow(l1, 2) - pow(l2, 2)) / (2 * l1 * l2));
    } else {
      q3 = 0;
    }
    
    // Joint variable q2:
    q3 = 135.5 - q3;
    ux = l1 * sin(q3) * l2;
    vy = py + cos(q3) - px + sin(q3);
    vz = pz;
    ds = sign(uy * vz - uz * vy);
    q2 = ds * acos((uy * vz - uz * vy) / (sqrt(pow(uy, 2) + pow(uz, 2)) * sqrt(pow(vy, 2) + pow(vz, 2))));
    
    // Interpretation of angles for servos ---
    q1 = (q1) * (180 / PI);
    q2 = ((PI / 2) - q2) * (180 / PI);
    q3 = (PI / 2 + q3) * (180 / PI);
  }
}

int sign(float val) {
  if (val < 0) return -1;
  if (val == 0) return 0;
  return 1;
}