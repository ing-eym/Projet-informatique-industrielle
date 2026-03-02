#include <PinChangeInterrupt.h>
volatile long compteur_droit = 0; // compteur de front montant
volatile long compteur_gauche = 0;
// encodeur droit
int hallPin_droit = 7;   // INT6 
int canalB_droit = 23; //A5

bool flagInt = 0;

//Encodeur gauche
int hallPin_gauche = 8; //PCINT4
int canalB_gauche = 2; //PE2

void ISR_droit(){
  
  flagInt = 1;
}

void ISR_gauche(){
  static uint8_t last_etat = 0;
  uint8_t etat_current = digitalRead(hallPin_gauche);

  if (last_etat == 0 && etat_current == 1){
    //front montant detecté
    int B_gauche = digitalRead(canalB_gauche);
    // determiner le sens de rotation
    if (B_gauche == HIGH){// pole nord
      compteur_gauche ++;
    }
    else{// pole sud
      compteur_gauche --;
    }
    last_etat = etat_current;
  }
  
}

void setup() {
  Serial.begin(9600);
  pinMode(hallPin_droit, INPUT);
  pinMode(canalB_droit, INPUT);
  pinMode(hallPin_gauche, INPUT_PULLUP);
  pinMode(canalB_gauche, INPUT);
  
  attachInterrupt(digitalPinToInterrupt(hallPin_droit), ISR_droit, CHANGE);
  //attachPinChangeInterrupt(digitalPinToInterrupt(hallPin_gauche), ISR_gauche, RISING);
}

void loop() {
  

  if (flagInt){
    
    int A = digitalRead(hallPin_gauche) ^ digitalRead(canalB_droit);
    int B = digitalRead(canalB_droit);
    //machine  d etat
    static uint8_t lastState = 0;
    //uint8_t etat_current = digitalRead(hallPin_gauche);
    uint8_t state = (A << 1) | B;
    //front montant detecté
    
    Serial.print("Nombre de pas du moteur droit : ");

    // determiner le sens de rotation
    switch (lastState) {

    case 0: // A=0 B=0
      
      if (state == 1) compteur_droit--;   // arriere
      if (state == 2) compteur_droit++;   // avant
      Serial.print("Nombre de pas du moteur droite : "); 
      Serial.println(compteur_droit);
      break;

    case 1: // A=0 B=1
      if (state == 3) compteur_droit--;   // arriere
      if (state == 0) compteur_droit++;   // avant
      Serial.print("Nombre de pas du moteur droite : "); 
      Serial.println(compteur_droit);
      break;

    case 2: // A=1 B=0
      if (state == 0) compteur_droit--;   // arriere
      if (state == 3) compteur_droit++;   // avant
      Serial.print("Nombre de pas du moteur droite : "); 
      Serial.println(compteur_droit);
      break;

    case 3: // A=1 B=1
      if (state == 2) compteur_droit++;   // avant
      if (state == 1) compteur_droit--;   // arrière
      Serial.print("Nombre de pas du moteur droite : "); 
      Serial.println(compteur_droit);
      break;
    }

    lastState = state;
    flagInt = 0;
  }

    
}
  // int valeur = digitalRead(hallPin_1);
  // Serial.println(valeur);
  //Serial.print("Nombre de pas du moteur gauche : "); 
  //Serial.println(compteur_gauche);
     



  
