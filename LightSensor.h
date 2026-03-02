#ifndef LIGHTSENSOR_H
// Empêche l’inclusion multiple du fichier

#define LIGHTSENSOR_H
// Définit LIGHTSENSOR_H comme inclus

#include <Arduino.h>
// Inclut les fonctions et types de base Arduino

// Déclaration de la classe LightSensor
class LightSensor {

  private:
    // Broche sur laquelle est branché le capteur de ligne
    uint8_t pin;   

    // Seuil de détection pour différencier le noir du blanc
    int threshold; 

  public:
    // Constructeur de la classe LightSensor
    // p = broche du capteur
    // t = seuil de détection (par défaut 700)
    LightSensor(uint8_t p, int t = 700);
    
    // Fonction qui indique si le capteur est sur la ligne noire
    // Retourne true si noir détecté, sinon false
    bool isOnLine();
};

#endif
// Fin de la protection contre inclusions multiples
