#pragma once

#include <iostream>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

class DirectoryAnalyzator {
public:
	static std::vector<fs::directory_entry> find_txt_files(const std::string& directory_path);
	static bool verify_directory_path(const std::string& directory_path);
	static bool verify_file_path(const std::string& file_path);
};