#include <IRremote.hpp>
#include "carMotors.h"      // Bibliothèque pour contrôler les moteurs du robot
#include "LineDriver.h"    // Bibliothèque pour la gestion du suivi de ligne
#include "LedIndicator.h"  // Bibliothèque pour gérer la LED RGB d’état
#include "telecommande.h"  // Bibliothèque pour la télécommande infrarouge
#include "UltraSonic.h"    // Bibliothèque pour le capteur ultrason

// Objets
CarMotors engine;                  // Objet moteur pour contrôler les roues
LineDriver driver(A0, A1, A2);     // Objet suiveur de ligne avec capteurs sur A0, A1, A2
LedIndicator statusLed;            // Objet pour la LED d’état
Telecommande telecommande(9);      // Objet télécommande IR sur la pin 9
UltraSonic sonar;                  // Objet capteur ultrason

int intersectionCount = 0;         // Compteur d’intersections détectées
bool canRun = false;               // Indique si le robot a le droit de démarrer

void setup() {
    engine.init(130);              // Initialise les moteurs avec une vitesse de base de 130
    statusLed.init();              // Initialise la LED RGB
    telecommande.init();           // Initialise le récepteur infrarouge
    sonar.init();                  // Initialise le capteur ultrason
    statusLed.setColor(CRGB::Orange); // Met la LED en orange (en attente)
    Serial.begin(9600);             // Démarre la communication série à 9600 bauds
}

void loop() {
    if (!canRun) {                                 // Si le robot n’a pas encore le droit de rouler
        if (telecommande.estAppuyeOk()) {          // Si on appuie sur le bouton OK de la télécommande
            canRun = true;                         // Autorise le robot à démarrer
        }
    } 
    else {                                        // Sinon (le robot peut rouler)
        float dist = sonar.getDistance();          // Mesure la distance avec le capteur ultrason
        Serial.println(dist);                      // Affiche la distance dans le moniteur série

        if (dist < 100) {                          // Si un obstacle est à moins de 100 mm
            statusLed.setColor(CRGB::Red);         // LED rouge = danger
            engine.setSpeed(0);                    // Arrête le robot
        } 
        else if (dist > 300) {                     // Si l’obstacle est à plus de 300 mm
            statusLed.setColor(CRGB::Green);       // LED verte = tout va bien
            engine.setSpeed(100);                  // Vitesse normale
        }  
        else if (dist < 300) {                     // Si l’obstacle est entre 100 mm et 300 mm
            statusLed.setColor(CRGB::Red);        // LED rouge = ralentissement
            engine.setSpeed(50);                   // Vitesse réduite
        }

        driver.update(engine, sonar, intersectionCount); // Met à jour le suivi de ligne et intersections
    }
}

