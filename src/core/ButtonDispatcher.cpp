#include "ButtonDispatcher.h"
#include <Arduino.h>
#include "ModeManager.h"
#include "../music/MusicMode.h"
#include "../maps/MapMode.h"
#include "../comms/CommsMode.h"

	namespace ButtonDispatcher {

		static const char* BTN_NAMES[] = { "NONE", "UP", "DOWN", "LEFT", "RIGHT", "A", "B" };

		void dispatch(Buttons::ButtonID btn) {
			using namespace ModeManager;
			Serial.print("[Dispatcher] btn="); Serial.print(BTN_NAMES[btn]);
			Serial.print(" mode="); Serial.println(modeName(currentMode()));

			switch (currentMode()) {
				case HOME:
					// Home: LEFT/RIGHT cycle selection, A selects
					if (btn == Buttons::BTN_LEFT) {
						prevSelection();
						Serial.print("[Dispatcher] HOME selection <- ");
						Serial.println(modeName(selectedMode()));
					} else if (btn == Buttons::BTN_RIGHT) {
						nextSelection();
						Serial.print("[Dispatcher] HOME selection -> ");
						Serial.println(modeName(selectedMode()));
					} else if (btn == Buttons::BTN_A) {
						Serial.print("[Dispatcher] HOME enter ");
						Serial.println(modeName(selectedMode()));
						selectSelected();
					}
					break;

				case MUSIC:
					MusicMode::onButton(btn);
					break;

				case COMMS:
					CommsMode::onButton(btn);
					break;

				case MAP:
					MapMode::onButton(btn);
					break;

				case SETTINGS:
					// ...
					break;
			}
		}
	}
