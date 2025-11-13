#include "MapMode.h"
#include <Arduino.h>
#include "../core/ModeManager.h"

namespace MapMode {

    void update() {
        // future: update map view and data
        // Serial.println("[Map] update");
    }

    void onButton(Buttons::ButtonID btn) {
        switch(btn) {
            case Buttons::BTN_UP:    Serial.println("[Map] Zoom in"); break;
            case Buttons::BTN_DOWN:  Serial.println("[Map] Zoom out"); break;
            case Buttons::BTN_LEFT:  Serial.println("[Map] Pan left"); break;
            case Buttons::BTN_RIGHT: Serial.println("[Map] Pan right"); break;
            case Buttons::BTN_A:     Serial.println("[Map] Waypoint menu"); break;
            case Buttons::BTN_B:
                Serial.println("[Map] Back to Home");
                ModeManager::switchMode(ModeManager::HOME);
                break;
            default: break;
        }
    }

}
