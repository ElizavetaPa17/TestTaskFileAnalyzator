#include "IndexManager.h"

#include <fstream>
#include <iostream>
#include <thread>
#include "utility.h"

const int CPU_COUNT = std::thread::hardware_concurrency();

IndexManager::indexes_map_value_t IndexManager::get_word_positions(const std::string& word) {
	if (!is_word(word)) {
		throw std::invalid_argument("parameter is not a word");
	}

	if (_indexes.contains(word)) {
		return _indexes[word];
	} else {
		return indexes_map_value_t();
	}
}

std::set<std::string> IndexManager::get_all_words() {
	std::set<std::string> all_words;
	for (auto& word_position : _indexes) {
		all_words.insert(word_position.first);
	}

	return all_words;
}

const IndexManager::indexes_map_t& IndexManager::get_index() {
	return _indexes;
}

void IndexManager::load_word_positions(const fs::directory_entry& file) {
	std::ifstream if_file(file.path());
	if (!if_file) {
		throw std::exception("failed to open file to load index");
	}

	_indexes.clear();

	std::stringstream file_content;
	file_content << if_file.rdbuf();

	std::string line;
	std::string word, file_path, line_number;
	bool is_error = false;
	while (!is_error && std::getline(file_content, line)) {
		std::string line_type = line.substr(0, sizeof("WORD:"));
		if (line_type == "WORD: ") {
			word = line.substr(sizeof("WORD:"), std::string::npos);

			if (!_indexes.contains(word)) {
				_indexes.insert({ word, indexes_map_value_t() });
			}
		} else if (line_type == "FILE: ") {
			if (word.empty()) {
				is_error = true; 
				break;	
			}

			file_path = line.substr(sizeof("FILE:"), std::string::npos);
		} else if (line_type == "LINE: ") {
			if (file_path.empty()) {
				is_error = true;
				break;
			}

			line = line.substr(sizeof("LINE:"), std::string::npos);
			size_t line_number = std::atoll(line.c_str());
			_indexes[word][file_path].insert(line_number);
		} else if (line == utility_constants::WORD_BLOCK_DELIMETER) {
			word.clear();
			file_path.clear();
		} else if (line.empty()) {
			file_path.clear();
			continue;
		} else {
			is_error = true;
		}
	}

	if (is_error) {
		_indexes.clear();
		throw std::exception("incorrect index from file");
	}
}

void IndexManager::build_word_positions(const std::vector<fs::directory_entry>& txt_files) {
	size_t counter = 1;
	while (counter <= txt_files.size()) {
		if (counter % (CPU_COUNT + 1) == 0) {
			launch_thread_block();

			_data_file_units.clear();
			_workers.clear();
		}

		_data_file_units.push_back({ txt_files[counter - 1], utility_types::indexes_map_value_t() });
		++counter;
	}

	launch_thread_block();
}

/*void IndexManager::build_word_positions(const std::vector<fs::directory_entry>& txt_files) {
	for (auto& txt_file : txt_files) {
		std::string file_path(txt_file.path().string());
		std::ifstream file_reader(file_path);

		std::string line;
		size_t line_number = 0;
		while (std::getline(file_reader, line)) {
			std::vector<std::string> words = input_utility::split_line_string(line);

			for (auto& word : words) {
				input_utility::normalize(word);
				input_utility::trim(word);

				if (!_indexes.contains(word)) {
					_indexes.insert({ word, indexes_map_value_t() });
				}

				_indexes[word][file_path].insert(line_number);
			}

			++line_number;
		}
	}
}*/

bool IndexManager::is_word(const std::string& word) {
	return std::count_if(word.begin(), word.end(), [](char c) { return !(std::isalnum(c)); }) == 0;
}

void IndexManager::launch_thread_block() {
	for (size_t i = 0; i < _data_file_units.size(); ++i) {
		_workers.push_back(std::thread(utility_thread::unit_work, &_data_file_units[i]));
	}
	for (size_t i = 0; i < _data_file_units.size(); ++i) {
		_workers[i].join();
	}

	for (size_t i = 0; i < _data_file_units.size(); ++i) {
		for (auto& word : _data_file_units[i].words) {
			if (!_indexes.contains(word.first)) {
				_indexes.insert({ word.first, indexes_map_value_t() });
			}

			for (auto position : word.second) {
				_indexes[word.first][_data_file_units[i].txt_file.path().string()].insert(position);
			}
		}
	}
}