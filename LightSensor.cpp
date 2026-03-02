#include "LightSensor.h"
// Inclut la déclaration de la classe LightSensor

// Constructeur de la classe LightSensor
// p = broche du capteur, t = seuil de détection (par défaut 700)
LightSensor::LightSensor(uint8_t p, int t) : pin(p), threshold(t) {
    
    // Définit la broche du capteur comme entrée
    pinMode(pin, INPUT);
}

// Fonction qui vérifie si le capteur détecte la ligne noire
bool LightSensor::isOnLine() {

    // Lit la valeur analogique de la broche
    // Si la valeur lue est supérieure au seuil, alors on est sur la ligne
    return analogRead(pin) > threshold;
}
