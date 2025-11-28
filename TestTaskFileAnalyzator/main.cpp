#include <iostream>

#include "DirectoryAnalyzator.h"
#include "IndexManager.h"
#include "InputManager.h"
#include "OutputManager.h"

// C:\\cpp_projects\\TestTaskFileAnalyzator\\large_file_for_test
// C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories
// C:\\cpp_projects\\TestTaskFileAnalyzator\\test_save_index.txt

void input_index_data_console();
void input_index_data_file();
void handle_exit();

IndexManager index_manager;

int main() {
	try {
		int input_mode = InputManager::get_input_mode();
		switch (input_mode) {
			case InputManager::INPUT_MODE::CONSOLE: {
				input_index_data_console();
				break;
			}
			case InputManager::INPUT_MODE::FILE: {
				input_index_data_file();
				break;
			}
		}

		while (true) {
			auto word = InputManager::get_word();
			if (word == "-1") {
				handle_exit();
				break;
	 		}

			utility_input::normalize(word);
			auto word_positions = index_manager.get_word_positions(word);
			OutputManager::output_word_positions(word_positions);
		}

	} catch (const std::invalid_argument& e) {
		std::cout << "\x1B[31mAn agrument error occured: \033[0m" << e.what();
	} catch (const std::exception e) {
		std::cout << "\x1B[31mAn error occured: \033[0m" << e.what();
	}
}

void input_index_data_console() {
	std::string directory_path = InputManager::get_directory_path();
	auto txt_files = DirectoryAnalyzator::find_txt_files(directory_path);
	index_manager.build_word_positions(txt_files);
}

void input_index_data_file() {
	std::string file_path = InputManager::get_file_path();
	if (DirectoryAnalyzator::verify_file_path(file_path)) {
		index_manager.load_word_positions(fs::directory_entry(file_path));
	} else {
		throw std::exception("no such file");
	}
}

void handle_exit () {
	int save_option = InputManager::get_save_option();
	switch (save_option) {
		case InputManager::SAVE_OPTION::SAVE: {
			std::string file_path = InputManager::get_file_path();
			OutputManager::save_index_to_file(file_path, index_manager.get_index());
			break;
		}
		case InputManager::SAVE_OPTION::NO_SAVE: { break; }
	}
}