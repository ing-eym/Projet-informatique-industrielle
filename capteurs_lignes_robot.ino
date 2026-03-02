#include <Zumo32U4.h>
Zumo32U4LineSensors lineSensors; // pour lire les capteurs de ligne

int PH_L = 16; // D16 DIRECTION MOTEUR GAUCHE
int EN_PWM_L = 10; // D10 PWM
int PH_R = 15; // D15 DIRECTION MOTEUR DROIT
int EN_PWM_R = 9; // D10 PWM
//int val =0;
int LED_IR = 11;
// configuration des capteurs
// int DN1 = A0;
// int DN2 = A2;
// int DN3 = A3;
// int DN4 = 4;
// int DN5 = 12;

// seuil de detection d'une ligne noire
int threshold =315;
#define NUM_SENSORS 5
uint16_t lineSensorValues[NUM_SENSORS];//tableau qui contient les 5valeurs des capteurs

//bool useEmitters = true;//LED_IR allumées
// the setup function runs once when you press reset or power the board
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

void setup() {
  Serial.begin(9600);
  lineSensors.initFiveSensors();// configure les 5 capteurs de ligne
  
  
  // initialize digital pins as input/output
  pinMode(PH_L, OUTPUT);
  pinMode(PH_R, OUTPUT);
  //pinMode(LED_IR, OUTPUT);
  digitalWrite(PH_L, HIGH);
  digitalWrite(PH_R, HIGH);
  
}

void loop(){

  // Read the line sensors.
  lineSensors.read(lineSensorValues, QTR_EMITTERS_ON);
  

  bool ligne = false;
  for(int i = 0; i< NUM_SENSORS; i++){
    if (lineSensorValues[0] < threshold || lineSensorValues[2] < threshold || lineSensorValues[4] < threshold){
      ligne = false;
    }
    else {
      ligne = true;
    }
  }

  if (!ligne){ // ligne non detectée
    // arret
    moveRobot(-150, -150);
    
    //tournerDroite(150, 333);
  }
  else {//ligne detectee = arret  
    moveRobot(10, 10);
  }
  // digitalWrite(LED_IR, HIGH); // activer les LED IR
  // delay(5000);
  // digitalWrite(LED_IR, LOW); // eteindre les LED IR
  //int valeur_1 = analogRead(A0);
  //delay(20);
}

