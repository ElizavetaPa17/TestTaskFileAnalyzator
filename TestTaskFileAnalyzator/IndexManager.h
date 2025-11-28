#pragma once

#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <filesystem>
#include <thread>
#include "utility.h"

namespace fs = std::filesystem;

class IndexManager {
public:
	using indexes_map_t = utility_types::indexes_map_t;
	using indexes_map_value_t = indexes_map_t::value_type::second_type;

	indexes_map_value_t get_word_positions(const std::string& word);
	std::set<std::string> get_all_words();
	const indexes_map_t& get_index();

	void build_word_positions(const std::vector<fs::directory_entry>& txt_files);
	void load_word_positions(const fs::directory_entry& file);

private:
	bool is_word(const std::string& word);
	void launch_thread_block();

	indexes_map_t _indexes;
	std::vector<utility_types::UnitFileData> _data_file_units;
	std::vector<std::thread>  _workers;
};	