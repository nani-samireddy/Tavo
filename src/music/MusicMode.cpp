#include "MusicMode.h"
#include <Arduino.h>
#include "../core/ModeManager.h"

namespace MusicMode {

	void update() {
		// future: read audio buffer, update UI
	}

	void onButton(Buttons::ButtonID btn) {

		switch(btn) {
			case Buttons::BTN_LEFT:  Serial.println("[Music] Prev track"); break;
			case Buttons::BTN_RIGHT: Serial.println("[Music] Next track"); break;
			case Buttons::BTN_UP:    Serial.println("[Music] Volume +"); break;
			case Buttons::BTN_DOWN:  Serial.println("[Music] Volume -"); break;
			case Buttons::BTN_A:     Serial.println("[Music] Play/Pause"); break;
			case Buttons::BTN_B:
				Serial.println("[Music] Back to Home");
				ModeManager::switchMode(ModeManager::HOME);
				break;
			default: break;
		}
	}

}
