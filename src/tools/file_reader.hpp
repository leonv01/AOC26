#ifndef AOC26_TOOLS_FILE_READER_HPP_
#define AOC26_TOOLS_FILE_READER_HPP_

#include <vector>
#include <string>

struct FileData{
    static void readFile(const std::string path, std::vector<std::string> &data);
};

#endif // AOC26_TOOLS_FILE_READER_HPP_