#pragma once

#include <iostream>
#include <fstream>
#include "utility.h"

class InputManager {
public:
	enum INPUT_MODE {
		CONSOLE = 1,
		FILE = 2
	};

	enum SAVE_OPTION {
		SAVE = 1,
		NO_SAVE = 2
	};

	static int get_input_mode();
	static int get_save_option();
	static std::string get_directory_path();
	static std::string get_file_path();
	static std::string get_word();
};