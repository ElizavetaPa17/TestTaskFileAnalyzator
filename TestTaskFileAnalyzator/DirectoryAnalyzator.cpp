#include "DirectoryAnalyzator.h"

#include <fstream>

std::vector<fs::directory_entry> DirectoryAnalyzator::find_txt_files(const std::string& directory_path) {
	std::vector<fs::directory_entry> txt_files;

	if (verify_directory_path(directory_path)) {
		for (auto& entry : fs::recursive_directory_iterator(directory_path)) {
			if (fs::is_regular_file(entry) && entry.path().extension() == ".txt") {
				txt_files.push_back(entry);
			}
		}
	} else {
		throw std::invalid_argument("no such directory");
	}

	return txt_files;
}

bool DirectoryAnalyzator::verify_directory_path(const std::string& directory_path) {
	fs::path path(directory_path);
	if (fs::is_directory(path)) {
		return true;
	}

	return false;
}

bool DirectoryAnalyzator::verify_file_path(const std::string& file_path) {
	std::ifstream file(file_path);

	return file.good();
}