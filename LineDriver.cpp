#include "LineDriver.h"

// Constructeur, initialise les 3 capteurs 
LineDriver::LineDriver(uint8_t pLeft, uint8_t pCenter, uint8_t pRight) 
  : left(pLeft), center(pCenter), right(pRight), intersectionCheckCount(0), intersectionDetected(false) {}

// Dans linedriver.cpp
void LineDriver::update(CarMotors &engine, UltraSonic &sonar, int &intersectionCount) {
    bool L = left.isOnLine();   
    bool C = center.isOnLine(); 
    bool R = right.isOnLine();  

    if (L && C && R) {
        // Intersection
        intersectionCheckCount++;
        if (intersectionCheckCount >= CONFIRM_LIMIT && !intersectionDetected) {
            intersectionCount++;
            intersectionDetected = true; 
        }
        sonar.turnHead(90); // Regarde devant
    } else {
        intersectionDetected = false;
        intersectionCheckCount = 0;

        if (C && !L && !R) {
            engine.goForward();
            sonar.turnHead(90);  // Centré
        }
        else if (L) {
            engine.drive(0.0, 1.0); 
            sonar.turnHead(60);  // regardé vers la GAUCHE
        }
        else if (R) {
            engine.drive(1.0, 0.0); 
            sonar.turnHead(120); // regardé vers la DROITE
        }
        else {
            engine.stop();
            sonar.turnHead(90);
        }
    }
}