#include "ModeManager.h"
#include <Arduino.h>
#include "ButtonDispatcher.h"
#include "../music/MusicMode.h"
#include "../maps/MapMode.h"
#include "../comms/CommsMode.h"

namespace ModeManager {

static Mode mode = HOME;
// Selection shown on HOME (cycle through non-HOME modes)
static Mode selection = MUSIC;

static Mode nextOf(Mode m) {
    switch (m) {
        case HOME: return MUSIC;
        case MUSIC: return COMMS;
        case COMMS: return MAP;
        case MAP: return SETTINGS;
        case SETTINGS: return MUSIC; // wrap, skip HOME
    }
    return MUSIC;
}

static Mode prevOf(Mode m) {
    switch (m) {
        case HOME: return SETTINGS;
        case MUSIC: return SETTINGS;
        case COMMS: return MUSIC;
        case MAP: return COMMS;
        case SETTINGS: return MAP;
    }
    return SETTINGS;
}

const char* modeName(Mode m) {
    switch (m) {
        case HOME: return "HOME";
        case MUSIC: return "MUSIC";
        case COMMS: return "COMMS";
        case MAP: return "MAP";
        case SETTINGS: return "SETTINGS";
    }
    return "UNKNOWN";
}

void init() {
    Serial.println("[ModeManager] init");
    mode = HOME;
    selection = MUSIC;
    Serial.print("[ModeManager] current="); Serial.print(modeName(mode));
    Serial.print(" selection="); Serial.println(modeName(selection));
}

void switchMode(Mode m) {
    if (mode == m) {
        Serial.print("[ModeManager] switchMode (noop) ");
        Serial.println(modeName(m));
        return;
    }
    Serial.print("[ModeManager] switchMode ");
    Serial.print(modeName(mode));
    Serial.print(" -> ");
    Serial.println(modeName(m));
    mode = m;
    if (mode == HOME) {
        // When entering HOME, keep last selection or set to MUSIC if HOME/invalid
        if (selection == HOME) selection = MUSIC;
        Serial.print("[ModeManager] HOME selection=");
        Serial.println(modeName(selection));
    }
}

Mode currentMode() {
    return mode;
}

void nextSelection() {
    selection = nextOf(selection);
    Serial.print("[ModeManager] selection next -> ");
    Serial.println(modeName(selection));
}

void prevSelection() {
    selection = prevOf(selection);
    Serial.print("[ModeManager] selection prev -> ");
    Serial.println(modeName(selection));
}

Mode selectedMode() {
    return selection;
}

void selectSelected() {
    Serial.print("[ModeManager] select ");
    Serial.println(modeName(selection));
    switchMode(selection);
}

void update() {
    // Optional: periodic log for current mode (comment if too chatty)
    // Serial.print("[ModeManager] update -> "); Serial.println(modeName(mode));

    switch(mode) {
        case HOME:      /* render home */ break;
        case MUSIC:     MusicMode::update(); break;
        case COMMS:     CommsMode::update(); break;
        case MAP:       MapMode::update(); break;
        case SETTINGS:  /* settings */ break;
    }
}

}
