#ifndef LEDINDICATOR_H
// Empêche l’inclusion multiple du fichier (protection)

#define LEDINDICATOR_H
// Définit LEDINDICATOR_H comme étant inclus

#include <FastLED.h>
// Inclut la bibliothèque FastLED pour contrôler les LEDs RGB

class LedIndicator { 
// Déclare la classe LedIndicator (gestion de la LED RGB)

  private:
    CRGB leds[1];
    // Tableau de 1 LED de type CRGB (R = rouge, G = vert, B = bleu)

    static const uint8_t PIN_LED = 4;
    // Broche Arduino sur laquelle est branchée la LED (pin 4)

  public:
    void init() {
        // Fonction pour initialiser la LED
        FastLED.addLeds<NEOPIXEL, PIN_LED>(leds, 1);
        // Indique à FastLED qu’on a 1 LED de type NEOPIXEL sur la pin 4

        FastLED.setBrightness(50);
        // Règle la luminosité de la LED (0 à 255)
    }

    void setColor(CRGB color) {
        // Fonction pour changer la couleur de la LED
        leds[0] = color;
        // Met la LED à la couleur demandée

        FastLED.show();
        // Envoie la couleur à la LED (mise à jour physique)
    }
};

#endif
// Fin de la protection contre inclusions multiples
