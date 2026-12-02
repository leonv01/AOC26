#include <iostream>

#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <sstream>

#include "tools/file_reader.hpp"

static size_t count(std::string &data, const std::string &pattern)
{
    size_t lastCheckpoint = 0;
    size_t total = 0;
    size_t patternIdx = 0;

    std::for_each(data.begin(), data.end(), [&lastCheckpoint, &total, &pattern, &patternIdx](const char c){
        for (size_t i = 0; i < pattern.length() + 1; i++)
        {
            if (c == pattern.at((patternIdx + i) % pattern.length()) && i > 0)
            {
                lastCheckpoint = i;
                patternIdx += i;
                break;
            }
        }

        total += lastCheckpoint;
    }); 

    return total;
}

int main(void)
{
    auto data = std::vector<std::string>();
    // data.push_back("vrvbvg");
    const std::string pattern = "roygbv";

    FileData::readFile("input/input_day2.txt", data);

    std::cout << "Part 1: " << count(data[0], pattern) << std::endl;

    /* -------------------------------------------------------------------------- */

    // map characters
    auto map = std::unordered_map<char, int>(pattern.length());

    // count characters
    std::for_each(data[0].begin(), data[0].end(), [&map](const char c){
        auto key = map.find(c);
        if (key != map.end())
        {
            map[c] += 1;
        }
        else 
        {
            map[c] = 1;
        }
    });

    // create string stream for string manipulation
    std::stringstream ss;

    // reverse order of char indexing (always total length of string -1 as offset)
    for (int i = pattern.length(); i > 0; i--)
    {
        int guard = i % pattern.length();
        const char c = pattern[guard];
        ss << std::string(map[c], c);
    }
    std::string res = ss.str();
    std::cout << "Part 2: " << count(res, pattern) << std::endl;
    
    return 0;
}