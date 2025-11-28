#include "utility.h"

#include <algorithm>
#include <sstream>
#include <iostream>
#include <fstream>

namespace utility_input {
	void trim(std::string& str) {
		ltrim(str);
		rtrim(str);
	}

	void ltrim(std::string& str) {
		str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) {
			return !std::isspace(ch);
		}));
	}

	void rtrim(std::string& str) {
		str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
			return !std::isspace(ch);
		}).base(), str.end());
	}

	void normalize(std::string& str) {
		std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
	}

	std::vector<std::string> split_line_string(const std::string& str) {
		std::vector<std::string> splitted_string;
		std::istringstream stream_line(str);
		std::string word, buffer;

		for (auto ch : str) {
			if (std::isalnum(ch)) {
				word.push_back(ch);
			}
			else {
				if (!word.empty()) {
					splitted_string.push_back(word);
					word.clear();
				}
			}
		}

		if (!word.empty()) {
			splitted_string.push_back(word);
			word.clear();
		}

		return splitted_string;
	}
}

namespace utility_thread {
	int unit_work(utility_types::UnitFileData* unit_data) {
		std::string file_path(unit_data->txt_file.path().string());
		std::ifstream file_reader(file_path);

		std::string line;
		size_t line_number = 0;
		while (std::getline(file_reader, line)) {
			std::vector<std::string> words = utility_input::split_line_string(line);

			for (auto& word : words) {
				utility_input::normalize(word);
				utility_input::trim(word);

				unit_data->words[word].insert(line_number);
			}

			++line_number;
		}

		return 0;
	}
}