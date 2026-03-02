int PH_L = 16; // D16 DIRECTION MOTEUR GAUCHE
int EN_PWM_L = 10; // D10 PWM
int PH_R = 15; // D15 DIRECTION MOTEUR DROIT
int EN_PWM_R = 9; // D10 PWM
int val =0;

// the setup function runs once when you press reset or power the board
void setup() {
  
  Serial.begin(9600);
  // initialize digital pins as input/output
  pinMode(PH_L, OUTPUT);
  pinMode(PH_R, OUTPUT);
  digitalWrite(PH_L, HIGH);
  digitalWrite(PH_R, HIGH);
  
}

// the loop function runs over and over again forever
//void loop() {
//  
// /*for (int val = 0; val <= 200; val += 5) {
//  analogWrite(EN_PWM_R, val);
//  Serial.println(val);
//  //analogWrite(EN_PWM_R, val);
//  delay(500);
//  } */
////   Exemple : reculer
////  moveRobot(150, 150);
////  delay(1000);
////
////  // avancer
////  moveRobot(-150, -150);
////  delay(1000);
//
//  // tourner sur place à droite
//  moveRobot(150, -150);
//  delay(1000);
//
//  // stop
////  moveRobot(0, 0);
////  delay(1000);
//
// 
//}
// deplacement du robot
void moveRobot(int leftSpeed, int rightSpeed) {
  // leftSpeed, rightSpeed : -255 à +255
  if (leftSpeed >= 0) {
    digitalWrite(PH_L, HIGH); // move reverse
    analogWrite(EN_PWM_L, leftSpeed);
  } else {
    digitalWrite(PH_L, LOW); // move forward
    analogWrite(EN_PWM_L, -leftSpeed);
  }

  if (rightSpeed >= 0) {
    digitalWrite(PH_R, HIGH);
    analogWrite(EN_PWM_R, rightSpeed);// move reverse
  } else {
    digitalWrite(PH_R, LOW);
    analogWrite(EN_PWM_R, -rightSpeed); // move forward
  }
}
void avancer(int speed, int t) {
  moveRobot(speed, speed);
  delay(t);
  moveRobot(0, 0);
}

void tournerDroite(int speed, int t) {
  moveRobot(speed, -speed);
  delay(t);
  moveRobot(0, 0);
}

void loop() {
  //moveRobot(150,-150);
  //carré
  for (int i = 0; i < 4; i++) {
    avancer(150, 1000);
    tournerDroite(150, 500);
  }

  delay(2000);

  //triangle
  for (int i = 0; i < 3; i++) {
    avancer(150, 1000);
    tournerDroite(150, 900); // angle 120° approx
  }
delay(2000);

  //while (1);
}
