#include <Arduino.h>
#include "core/ModeManager.h"
#include "input/Buttons.h"

void setup() {
		Serial.begin(115200);
		Buttons::init();
		ModeManager::init();
}

void loop() {
		Buttons::update();
		ModeManager::update();
}
