#pragma once
#include <Arduino.h>

namespace ModeManager {

	enum Mode {
		HOME,
		MUSIC,
		COMMS,
		MAP,
		SETTINGS
	};

	void init();
	void update();
	void switchMode(Mode m);
	Mode currentMode();

	// Debug helpers and Home selection handling
	const char* modeName(Mode m);
	void nextSelection();
	void prevSelection();
	Mode selectedMode();
	void selectSelected();
}
