#ifndef ULTRASONIC_H
// Empêche l’inclusion multiple du fichier

#define ULTRASONIC_H
// Définit ULTRASONIC_H comme inclus

#include <Arduino.h>
// Inclut les fonctions de base Arduino

#include <Servo.h>
// Inclut la bibliothèque pour contrôler un servomoteur

// Déclaration de la classe UltraSonic
class UltraSonic {

  private:
    // Broche sur laquelle est branché le servomoteur
    const int servo_pin = 10;

    // Broche de réception de l’écho du capteur ultrason
    const int echo_pin = 12;

    // Broche d’émission du signal ultrason
    const int trig_pin = 13;

    // Objet Servo pour contrôler la rotation du capteur
    Servo headServo; 

  public:
    // Fonction d'initialisation du capteur ultrason et du servo
    void init() {

        // Définit la broche echo comme entrée
        pinMode(echo_pin, INPUT);    

        // Définit la broche trig comme sortie
        pinMode(trig_pin, OUTPUT);  

        // Attache le servomoteur à la broche servo_pin
        // 500 et 2400 définissent les impulsions min et max
        headServo.attach(servo_pin, 500, 2400); 

        // Place la tête du capteur en position centrale (90°)
        turnHead(90); 
    }

    // Fonction qui mesure la distance avec le capteur ultrason
    float getDistance() {

        // Met la broche trig à LOW pour préparer l’impulsion
        digitalWrite(trig_pin, LOW);   

        // Petite pause pour stabiliser le signal
        delayMicroseconds(2);

        // Envoie une impulsion HIGH pour déclencher la mesure
        digitalWrite(trig_pin, HIGH);  

        // Attend 10 microsecondes
        delayMicroseconds(10);

        // Arrête l’impulsion
        digitalWrite(trig_pin, LOW);   

        // Mesure le temps de retour de l’écho et le convertit en distance
        // /5.8f correspond à la conversion en millimètres
        return pulseIn(echo_pin, HIGH) / 5.8f;   
    }

    // Fonction pour tourner la tête du capteur à un angle donné
    void turnHead(unsigned int angle) {

        // Attache le servo (au cas où il aurait été détaché)
        headServo.attach(servo_pin); 

        // Fait tourner le servomoteur à l’angle demandé
        headServo.write(angle);
    } 
};

#endif
// Fin de la protection contre inclusions multiples
