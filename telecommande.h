#ifndef TELECOMMANDE_H
#define TELECOMMANDE_H

#include <IRremote.hpp>

class Telecommande {

  private:
    uint8_t pin;

  public:
    Telecommande(uint8_t p) : pin(p) {}

    void init() {
        IrReceiver.begin(pin, ENABLE_LED_FEEDBACK);
    }

    bool estAppuyeOk() {

    if (IrReceiver.decode()) {

        uint32_t code = IrReceiver.decodedIRData.decodedRawData;
        // Ignore les répétitions (0x0)
        if (code == 0x0) {
            IrReceiver.resume();
            return false;
        }

        Serial.print("Code IR reçu : 0x");
        Serial.println(code, HEX);

        IrReceiver.resume();
        if (code == 0xBF40FF00) {
            return true;
        }
    }

    return false;
}

};

#endif

