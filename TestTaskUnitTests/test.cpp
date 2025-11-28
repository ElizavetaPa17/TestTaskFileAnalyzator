#include "pch.h"
#include "../TestTaskFileAnalyzator/DirectoryAnalyzator.h"
#include "../TestTaskFileAnalyzator/IndexManager.h"
#include "../TestTaskFileAnalyzator/InputManager.h"
#include "../TestTaskFileAnalyzator/OutputManager.h"

namespace fs = std::filesystem;

/*
	Структура Prepared Directory
	C:\CPP_PROJECTS\TESTTASKFILEANALYZATOR\TEST_DIRECTORIES
	file1.txt
	├───directory1 - file2.bmp
	│   ├───directory4 - file3.txt; file4.txt
	│   │   └───directory6 
	│   └───directory5 - file5.txt
	├───directory2 - file7.docx. file8.txt
	│   └───directory7 - file6.bmp
	└───directory3 - file9.xlsx

*/
TEST(InputUtilityCheck, RemovingSpacesByLeftSides) {
	std::string test_string("\t\n\t   dog");
	utility_input::trim(test_string);
	EXPECT_EQ(test_string, std::string("dog"));
}

TEST(InputUtilityCheck, RemovingSpacesByRightSides) {
	std::string test_string("apple    \t\n  \t\n");
	utility_input::trim(test_string);
	EXPECT_EQ(test_string, std::string("apple"));
}

TEST(InputUtilityCheck, RemovingSpacesByBothSides) {
	std::string test_string("\t    \ncat     \t\n");
	utility_input::trim(test_string);
	EXPECT_EQ(test_string, std::string("cat"));
}

TEST(InputUtilityCheck, SplitWords) {
	std::string test_string("lala\n\ntest(1) {  std::remove(\"lalala\"); }");
	std::vector<std::string> splitted_words = utility_input::split_line_string(test_string);
	std::vector<std::string> expected_words = { "lala", "test", "1", "std", "remove", "lalala"};
	EXPECT_TRUE(splitted_words == expected_words);
}

TEST(VerifyDirectory, NotDirectory) {
	EXPECT_FALSE(DirectoryAnalyzator::verify_directory_path(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directory\\file1.txt")));
}

TEST(VerifyDirectory, DirectoryExist) {
	EXPECT_TRUE(DirectoryAnalyzator::verify_directory_path(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories")));
}

TEST(VerifyDirectory, DirectoryNotExist) {
	EXPECT_FALSE(DirectoryAnalyzator::verify_directory_path(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directory_not_exist")));
}

TEST(FindTxtFiles, PreparedDirectory) {
	std::set<std::string> expected_txt_files({ 
		"C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\file1.txt", 
		"C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory4\\file3.txt", 
		"C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory4\\file4.txt", 
		"C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory5\\file5.txt", 
		"C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2\\file8.txt" 
	});

	std::vector<fs::directory_entry> actual_txt_files_v = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories"));
	std::set<std::string> actual_txt_files_s;
	for (auto& actual_txt_file : actual_txt_files_v) {
		actual_txt_files_s.insert(actual_txt_file.path().string());
	}
  
  EXPECT_TRUE(expected_txt_files == actual_txt_files_s);
}

TEST(FindTxtFiles, DirectoryEmpty) {
	std::vector<fs::directory_entry> actual_txt_files_v = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory4\\directory6"));
	EXPECT_TRUE(actual_txt_files_v.empty());
}

TEST(FindTxtFiles, DirectoryNotExist) {
	try {
		std::vector<fs::directory_entry> actual_txt_files_v = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories_not_exist"));
		FAIL();
	} catch (const std::invalid_argument& e) {
		EXPECT_EQ(e.what(), std::string("no such directory"));
	}
}

TEST(FindTxtFiles, NotDirectory) {
	try {
		std::vector<fs::directory_entry> actual_txt_files_v = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\file1.txt"));
		FAIL();
	}
	catch (const std::invalid_argument& e) {
		EXPECT_EQ(e.what(), std::string("no such directory"));
	}
}

/*
	Содержимое txt файлов:
	file1.txt
		dog cat dog
		apple orange juice
		London is a capital of Great Britain.
		London test

		capital1 of Greatest!
	file3.txt
		At vero eos et accusamus et iusto odio dignissimos ducimus qui 
		blanditiis praesentium voluptatum deleniti atque corrupti quos 
		dolores et quas molestias excepturi sint occaecati cupiditate 
		non provident, similique sunt in culpa qui officia deserunt 
		mollitia animi, id est laborum et dolorum fuga. Et harum 
		quidem rerum facilis est et expedita distinctio. Nam libero 
		tempore, cum soluta nobis est eligendi optio cumque nihil 
		impedit quo minus id quod maxime placeat facere possimus, 
		omnis voluptas assumenda est, omnis dolor repellendus. 
		Temporibus autem quibusdam et aut officiis debitis aut rerum 
		necessitatibus saepe eveniet ut et voluptates repudiandae test
		sint et molestiae non recusandae. Itaque earum rerum hic 
		tenetur a sapiente delectus, ut aut reiciendis voluptatibus 
		maiores alias consequatur aut perferendis doloribus asperiores repellat.

	file4.txt - файл содержит 5 пустых строк
	file5.txt
		bool operator==(std::default_sentinel_t) const noexcept {
			return *this == recursive_directory_iterator();
		}
		
	file8.txt
		lala test c++
		true false string 
		test false
*/
TEST(Index, CheckCaptureAllWords) {
	std::set<std::string> expected_words = {
		"lala", "test", "c", "true", "false", "string"
	};

	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(expected_words == index_manager.get_all_words());
}

TEST(Index, CheckCaptureWithEmptyFile) {
	std::set<std::string> expected_words = {
		"test", "at", "vero", "eos", "et", "accusamus", "iusto", "odio", "dignissimos", "ducimus", "qui", "blanditiis", "praesentium", "voluptatum", "deleniti", "atque", "corrupti", "quos", "dolores", "quas", "molestias", "excepturi", "sint", "occaecati", "cupiditate", "non", "provident", "similique", "sunt", "in", "culpa", "officia", "deserunt", "mollitia", "animi", "id", "est", "laborum", "dolorum", "fuga", "harum", "quidem", "rerum", "facilis", "expedita", "distinctio", "nam", "libero", "tempore", "cum", "soluta", "nobis", "eligendi", "optio", "cumque", "nihil", "impedit", "quo", "minus", "quod", "maxime", "placeat", "facere", "possimus", "omnis", "voluptas", "assumenda", "dolor", "repellendus", "temporibus", "autem", "quibusdam", "aut", "officiis", "debitis", "necessitatibus", "saepe", "eveniet", "ut", "voluptates", "repudiandae", "molestiae", "recusandae", "itaque", "earum", "hic", "tenetur", "a", "sapiente", "delectus", "reiciendis", "voluptatibus", "maiores", "alias", "consequatur", "perferendis", "doloribus", "asperiores", "repellat"
	};

	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory4\\"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(expected_words == index_manager.get_all_words());
}

TEST(Index, NotCapturePunctuation) {
	std::set<std::string> expected_words = {
		"bool", "operator", "std", "default", "sentinel", "t", "const", "noexcept", "return", "this", "recursive", "directory", "iterator"
	};

	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory5"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(expected_words == index_manager.get_all_words());
}

TEST(Index, CheckWordNotFound) {
	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(index_manager.get_word_positions("notexistword").empty());
}

TEST(Index, CheckWordPositionDeterminationWithDublicates) {
	std::unordered_map<std::string, std::set<size_t>> expected_positions = {
		{ "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2\\file8.txt", {0, 2}}
	};

	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(expected_positions == index_manager.get_word_positions("test"));
}

TEST(Index, CheckWordPositionDeterminationSeveralFiles) {
	std::unordered_map<std::string, std::set<size_t>> expected_positions = {
		{ "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2\\file8.txt", {0, 2}},
		{ "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory1\\directory4\\file3.txt", {10}},
		{ "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\file1.txt", {3} }
	};

	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\"));
	IndexManager index_manager;
	index_manager.build_word_positions(txt_files);

	EXPECT_TRUE(expected_positions == index_manager.get_word_positions("test"));
}

TEST(Index, FindNotWord) {
	std::vector<fs::directory_entry> txt_files = DirectoryAnalyzator::find_txt_files(std::string("C:\\cpp_projects\\TestTaskFileAnalyzator\\test_directories\\directory2"));
	IndexManager index_manager;

	index_manager.build_word_positions(txt_files);

	try {
		index_manager.get_word_positions("+");
		FAIL();
	} catch (std::invalid_argument& e) {
		EXPECT_EQ(e.what(), std::string("parameter is not a word"));
	}

	try {
		index_manager.get_word_positions("test word");
		FAIL();
	}
	catch (std::invalid_argument& e) {
		EXPECT_EQ(e.what(), std::string("parameter is not a word"));
	}
}

TEST(Index, LoadIndexFromCorrectFile) {
	std::string path = "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_index\\correct_index.txt";

	try {
		IndexManager index_manager;
		index_manager.load_word_positions(fs::directory_entry(path));
	}
	catch (...) {
		FAIL();
	}
}

TEST(Index, LoadIndexFromInCorrectFile) {
	std::string path = "C:\\cpp_projects\\TestTaskFileAnalyzator\\test_index\\incorrect_index.txt";
	std::ifstream file(path);

	try {
		if (!file) {
			FAIL("no such file");
		}

		IndexManager index_manager;
		index_manager.load_word_positions(fs::directory_entry(path));
		FAIL();
	}
	catch (std::exception& e) {
		EXPECT_EQ(e.what(), std::string("incorrect index from file"));
	}
}