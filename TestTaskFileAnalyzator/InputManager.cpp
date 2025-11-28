#include "InputManager.h"

#include <iostream>

int InputManager::get_input_mode() {
	std::string mode;
	std::cout << "Please, enter an input mode for indexes - console from scratch (1), load indexes from file (2): ";

	std::cin >> mode;

	if (std::cin.get() != '\n' || (mode != "1" && mode != "2")) {
		throw std::exception("invalid input mode");
	}

	if (mode == "1") {
		return INPUT_MODE::CONSOLE;
	} else {
		return INPUT_MODE::FILE;
	}
}

int InputManager::get_save_option() {
	std::string mode;
	std::cout << "Do you want to save the created index to a file - yes(1), no (2): ";

	std::cin >> mode;

	if (std::cin.get() != '\n' || (mode != "1" && mode != "2")) {
		throw std::exception("invalid save option");
	}

	if (mode == "1") {
		return SAVE_OPTION::SAVE;
	}
	else {
		return SAVE_OPTION::NO_SAVE;
	}
}

std::string InputManager::get_directory_path() {
	std::string input;
	std::cout << "Please, enter a directory path to analyze: ";
	std::cin >> input;

	utility_input::trim(input);
	return input;
}

std::string InputManager::get_file_path() {
	std::string input;
	std::cout << "Please, enter a file path: ";
	std::cin >> input;

	utility_input::trim(input);
	return input;
}

std::string InputManager::get_word() {
	std::string word;
	std::cout << "Please, enter a word to find (-1 to exit): ";
	std::cin >> word;

	if (std::cin.get() != '\n') {
		throw std::exception("one word expected");
	}

	utility_input::trim(word);
	return word;
}