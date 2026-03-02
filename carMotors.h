#pragma once
// Évite les inclusions multiples du fichier lors de la compilation

#include <Arduino.h>
// Inclut les définitions de base Arduino (types, pinMode, digitalWrite, etc.)

// Définition des pins 
#define PIN_Motor_PWMA 5   // Pin PWM pour la vitesse du moteur A (gauche)
#define PIN_Motor_PWMB 6   // Pin PWM pour la vitesse du moteur B (droit)
#define PIN_Motor_BIN_1 8  // Pin de direction du moteur B
#define PIN_Motor_AIN_1 7  // Pin de direction du moteur A
#define PIN_Motor_STBY 3   // Pin Standby (mise en veille) du module moteur

class CarMotors {
private:
  uint8_t currentSpeed;   // Stocke la vitesse actuelle du robot (0 à 255)
  bool isMoving;          // Indique si le robot est en train de bouger (true/false)

public:
  // Initialisation et configuration des pins
  void init(uint8_t p_speed);
  // Initialise les moteurs et fixe la vitesse de départ

  // Modifie la vitesse globale sans arrêter le robot
  void setSpeed(uint8_t p_speed) { currentSpeed = p_speed; }
  // Change la vitesse actuelle sans modifier la direction

  // Mouvements
  void goForward();     // Fait avancer le robot tout droit
  void goBackward();    // Fait reculer le robot tout droit
  void turnLeft();      // Fait tourner le robot sur place vers la gauche
  void turnRight();     // Fait tourner le robot sur place vers la droite

  // Commande de coefficient (ex: 1.0 pour 100% de vitesse, 0.5 pour 50%)
  void drive(float leftCoef, float rightCoef);
  // Contrôle séparément la vitesse des roues gauche et droite

  // Arrête tous les moteurs
  void stop();
  // Coupe la vitesse et arrête complètement le robot

  // Renvoie si le robot est en train de bouger ou non
  bool getIsMoving() { return isMoving; }
  // Permet de savoir si le robot est en mouvement (true) ou arrêté (false)
};
