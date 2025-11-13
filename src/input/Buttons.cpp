#include "Buttons.h"
#include "../config/pins.h"
#include "../core/ButtonDispatcher.h"

namespace Buttons {

static const char* BTN_NAMES[] = { "NONE", "UP", "DOWN", "LEFT", "RIGHT", "A", "B" };
static int pins[6] = { PIN_UP, PIN_DOWN, PIN_LEFT, PIN_RIGHT, PIN_A, PIN_B };
static int lastState[6] = {1,1,1,1,1,1};
static unsigned long lastTime[6];
static ButtonID lastEvent = BTN_NONE;

void init() {
	Serial.println("[Buttons] init");
	for (int i=0; i<6; i++) {
		pinMode(pins[i], INPUT_PULLUP);
		lastTime[i] = millis();
		Serial.print("[Buttons] pin set INPUT_PULLUP index=");
		Serial.print(i);
		Serial.print(" gpio=");
		Serial.println(pins[i]);
	}
}

void update() {
	unsigned long now = millis();

	for (int i=0; i<6; i++) {
		int state = digitalRead(pins[i]);

		if (state != lastState[i] && (now - lastTime[i]) > 40) {
			lastState[i] = state;
			lastTime[i] = now;

			if (state == LOW) {
				ButtonID id = (ButtonID)(i+1);
				Serial.print("[Buttons] pressed ");
				Serial.println(BTN_NAMES[id]);
				lastEvent = id;
				ButtonDispatcher::dispatch(id);
			}
		}
	}
}

ButtonID getPressed() {
	ButtonID e = lastEvent;
	lastEvent = BTN_NONE;
	return e;
}

}
