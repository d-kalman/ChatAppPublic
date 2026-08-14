#include <iostream>
#include "GUI.h"
#include "GUIImplementation.h"

std::unique_ptr<GUI> GUI::gui_factory() {
	return std::make_unique<GUIImplementation>();
}

