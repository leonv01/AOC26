#include "file_reader.hpp"

#include <fstream>
#include <iostream>

void FileData::readFile(const std::string path, std::vector<std::string> &data)
{
    std::ifstream f(path);

    if (f.is_open() == false)
    {
        std::cerr << "Error opening file";
        return;
    }

    std::string s;
    while (std::getline(f, s))
    {
        data.push_back(s);
    }

    f.close();
}