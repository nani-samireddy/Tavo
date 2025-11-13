#pragma once
#include <Arduino.h>

namespace Buttons {

	enum ButtonID {
		BTN_NONE,
		BTN_UP,
		BTN_DOWN,
		BTN_LEFT,
		BTN_RIGHT,
		BTN_A,
		BTN_B
	};

	void init();
	ButtonID getPressed();
	void update();   // polls and sends to dispatcher
}
