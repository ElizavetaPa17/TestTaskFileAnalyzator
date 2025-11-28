#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include <filesystem>

namespace fs = std::filesystem;

namespace utility_input {
	void trim(std::string& str);
	void rtrim(std::string& str);
	void ltrim(std::string& str);

	void normalize(std::string& str);

	std::vector<std::string> split_line_string(const std::string& str);
}

namespace utility_types {
	using indexes_map_t = std::unordered_map<std::string, std::unordered_map<std::string, std::set<size_t>>>;
	using indexes_map_value_t = indexes_map_t::value_type::second_type;

	class UnitFileData {
	public:
		fs::directory_entry txt_file;
		utility_types::indexes_map_value_t words;
	};
}

namespace utility_constants {
	const std::string WORD_BLOCK_DELIMETER = "---";
}

namespace utility_thread {
	int unit_work(utility_types::UnitFileData* unit_data);
}