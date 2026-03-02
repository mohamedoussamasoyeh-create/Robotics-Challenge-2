#ifndef LINEDRIVER_H
// Si LINEDRIVER_H n’est pas encore défini, on entre dans le fichier

#define LINEDRIVER_H
// Définit LINEDRIVER_H pour éviter les inclusions multiples

#include "LightSensor.h"
// Inclut la classe LightSensor (capteurs de ligne)

#include "carMotors.h"
// Inclut la classe CarMotors pour contrôler les moteurs

#include "UltraSonic.h" 
// Inclut la classe UltraSonic pour utiliser le capteur de distance

class LineDriver {
  private:
    LightSensor left;   
    // Capteur de lumière gauche

    LightSensor center; 
    // Capteur de lumière central

    LightSensor right;  
    // Capteur de lumière droit
    
    int intersectionCheckCount; 
    // Compteur pour vérifier plusieurs fois avant de valider une intersection

    bool intersectionDetected;  
    // Indique si une intersection est détectée ou non

    const int CONFIRM_LIMIT = 4; 
    // Nombre de confirmations nécessaires pour valider une intersection

    unsigned vitesse; 
    // Stocke la vitesse utilisée pour le suivi de ligne

  public:
    // Constructeur 
    LineDriver(uint8_t pLeft, uint8_t pCenter, uint8_t pRight);
    // Reçoit les pins des capteurs gauche, centre et droit
    
    // Fonction principale de suivi de ligne
    // Elle met à jour les moteurs, lit les capteurs et gère les intersections
    void update(CarMotors &motors, UltraSonic &sonar, int &count);
    // & = passage par référence (on modifie directement les objets)
};

#endif
// Fin de la protection contre les inclusions multiples
