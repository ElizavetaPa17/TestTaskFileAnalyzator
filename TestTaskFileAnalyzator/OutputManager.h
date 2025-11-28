#pragma once

#include <unordered_map>
#include <string>
#include <set>
#include "utility.h"

class OutputManager {
public:
	static void output_word_positions(const utility_types::indexes_map_value_t& word_positions);
	static void save_index_to_file(const std::string& file_path, const utility_types::indexes_map_t index);
};

