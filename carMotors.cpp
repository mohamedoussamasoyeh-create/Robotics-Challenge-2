#include "CarMotors.h"
// Inclut la déclaration de la classe CarMotors

// Initialisation et configure les broches et définit la vitesse de départ
void CarMotors::init(uint8_t p_speed) {
  currentSpeed = p_speed;        // Stocke la vitesse initiale du robot
  isMoving = false;              // Indique que le robot est à l’arrêt au départ

  // Définit les pins comme des sorties 
  pinMode(PIN_Motor_PWMA, OUTPUT); // Pin PWM pour la vitesse du moteur gauche (A)
  pinMode(PIN_Motor_PWMB, OUTPUT); // Pin PWM pour la vitesse du moteur droit (B)
  pinMode(PIN_Motor_AIN_1, OUTPUT); // Pin pour la direction du moteur A
  pinMode(PIN_Motor_BIN_1, OUTPUT); // Pin pour la direction du moteur B
  pinMode(PIN_Motor_STBY, OUTPUT);  // Pin pour activer / désactiver le module moteur
}

// Fait avancer le robot tout droit
void CarMotors::goForward() {
  isMoving = true;                         // Le robot est maintenant en mouvement
  digitalWrite(PIN_Motor_STBY, HIGH);     // Active le module moteur (sort du mode veille)
  digitalWrite(PIN_Motor_AIN_1, HIGH);     // Définit le sens avant pour le moteur A
  analogWrite(PIN_Motor_PWMA, currentSpeed); // Applique la vitesse au moteur A
  digitalWrite(PIN_Motor_BIN_1, HIGH);     // Définit le sens avant pour le moteur B
  analogWrite(PIN_Motor_PWMB, currentSpeed); // Applique la vitesse au moteur B
}

// Fait reculer le robot tout droit
void CarMotors::goBackward() {
  isMoving = true;                         // Le robot est en mouvement
  digitalWrite(PIN_Motor_STBY, HIGH);     // Active le module moteur
  digitalWrite(PIN_Motor_AIN_1, LOW);      // Définit le sens arrière pour le moteur A
  analogWrite(PIN_Motor_PWMA, currentSpeed); // Applique la vitesse au moteur A
  digitalWrite(PIN_Motor_BIN_1, LOW);      // Définit le sens arrière pour le moteur B
  analogWrite(PIN_Motor_PWMB, currentSpeed); // Applique la vitesse au moteur B
}

// Tourne sur place vers la gauche
void CarMotors::turnLeft() {
  isMoving = true;                         // Le robot est en mouvement
  digitalWrite(PIN_Motor_STBY, HIGH);     // Active le module moteur
  digitalWrite(PIN_Motor_AIN_1, HIGH);     // Le moteur A avance
  analogWrite(PIN_Motor_PWMA, currentSpeed); // Vitesse moteur A
  digitalWrite(PIN_Motor_BIN_1, LOW);      // Le moteur B recule
  analogWrite(PIN_Motor_PWMB, currentSpeed); // Vitesse moteur B
}

// Tourne sur place vers la droite
void CarMotors::turnRight() {
  isMoving = true;                         // Le robot est en mouvement
  digitalWrite(PIN_Motor_STBY, HIGH);     // Active le module moteur
  digitalWrite(PIN_Motor_AIN_1, LOW);      // Le moteur A recule
  analogWrite(PIN_Motor_PWMA, currentSpeed); // Vitesse moteur A
  digitalWrite(PIN_Motor_BIN_1, HIGH);     // Le moteur B avance
  analogWrite(PIN_Motor_PWMB, currentSpeed); // Vitesse moteur B
}

// Commande de précision qui gère chaque roue avec un coefficient (-1.0 à 1.0)
void CarMotors::drive(float leftCoef, float rightCoef) {
  isMoving = true;                         // Le robot est en mouvement

  // Limite les coefficients entre -1 et 1 pour éviter les valeurs invalides
  if (leftCoef < -1.0f) leftCoef = -1.0f;
  if (leftCoef > 1.0f)  leftCoef = 1.0f;
  if (rightCoef < -1.0f) rightCoef = -1.0f;
  if (rightCoef > 1.0f)  rightCoef = 1.0f;

  digitalWrite(PIN_Motor_STBY, HIGH);     // Active le module moteur

  // ----- Moteur Gauche (A) -----
  digitalWrite(PIN_Motor_AIN_1, leftCoef > 0.0f ? HIGH : LOW); 
  // Si coefficient positif → avance, sinon → recule

  analogWrite(PIN_Motor_PWMA, abs(leftCoef * currentSpeed)); 
  // Applique la vitesse proportionnelle au coefficient

  // ----- Moteur Droit (B) -----
  digitalWrite(PIN_Motor_BIN_1, rightCoef > 0.0f ? HIGH : LOW); 
  // Si coefficient positif → avance, sinon → recule

  analogWrite(PIN_Motor_PWMB, abs(rightCoef * currentSpeed)); 
  // Applique la vitesse proportionnelle au coefficient
}

// Arrête les moteurs
void CarMotors::stop() {
  isMoving = false;                        // Le robot est maintenant à l’arrêt
  digitalWrite(PIN_Motor_STBY, LOW);      // Met le module moteur en veille
  analogWrite(PIN_Motor_PWMA, 0);          // Coupe la puissance du moteur A
  analogWrite(PIN_Motor_PWMB, 0);          // Coupe la puissance du moteur B
}
