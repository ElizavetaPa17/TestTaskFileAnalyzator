#include "OutputManager.h"

#include <iostream>
#include <fstream>

void OutputManager::output_word_positions(const utility_types::indexes_map_value_t& word_positions) {
	if (word_positions.empty()) {
		std::cout << "\x1B[33mNot found \033[0m\n";
	}

	for (auto& word_position : word_positions) {
		std::cout << "\x1B[32mFILE: \033[0m" << word_position.first << '\n';

		for (auto& line : word_position.second) {
			std::cout << " \x1B[33mLINE: \033[0m" << line << '\n';
		}

		std::cout << "\n";
	}
}

void OutputManager::save_index_to_file(const std::string& file_path, const utility_types::indexes_map_t index) {
	std::ofstream file(file_path);
	if (!file) {
		throw std::exception("failed to open file to write index");
	}

	for (auto& words : index) {
		file << "WORD: " << words.first << '\n';

		for (auto& word_position : words.second) {
			file << "FILE: " << word_position.first << '\n';

			for (auto& line : word_position.second) {
				file << "LINE: " << line << '\n';
			}
		}

		file << utility_constants::WORD_BLOCK_DELIMETER << "\n";
	}

	std::cout << "\x1B[32mIndex was saved successfully. \033[0m\n";
}
