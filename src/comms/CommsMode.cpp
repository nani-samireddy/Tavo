#include "CommsMode.h"
#include <Arduino.h>
#include "../core/ModeManager.h"

namespace CommsMode {

    void update() {
        // future: handle communications state and UI
        // Serial.println("[Comms] update");
    }

    void onButton(Buttons::ButtonID btn) {
        switch(btn) {
            case Buttons::BTN_UP:    Serial.println("[Comms] Channel up"); break;
            case Buttons::BTN_DOWN:  Serial.println("[Comms] Channel down"); break;
            case Buttons::BTN_LEFT:  Serial.println("[Comms] Scan left"); break;
            case Buttons::BTN_RIGHT: Serial.println("[Comms] Scan right"); break;
            case Buttons::BTN_A:     Serial.println("[Comms] PTT"); break;
            case Buttons::BTN_B:
                Serial.println("[Comms] Back to Home");
                ModeManager::switchMode(ModeManager::HOME);
                break;
            default: break;
        }
    }

}
