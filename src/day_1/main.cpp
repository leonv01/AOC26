#include <iostream>

#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <numeric>
#include <iostream>
#include "tools/file_reader.hpp"

int multiply(int occ, std::pair<std::string, int> a)
{
    return occ * std::stoi(a.first);
}

int main(void)
{
    auto data = std::vector<std::string>();
    auto map = std::unordered_map<std::string, int>();
    
    // read file into vector
    read_file("/home/leonv/Projects/AOC26/src/day_1/input.txt", data);

    // count each id
    std::for_each(data.begin(), data.end(), [&map](std::string element){
        auto key = map.find(element);
        if (key != map.end())
        {
            map[element] += 1;
        }
        else 
        {
            map[element] = 0;
        }
    });
    
    // helper vector to sort by value
    std::vector<std::pair<std::string, int>> byValue;

    std::for_each(map.begin(), map.end(), [&byValue](std::pair<std::string, int> entry){ byValue.push_back(entry); });

    // sort by values descending
    std::sort(byValue.begin(), byValue.end(), [](const std::pair<std::string, int> &left, const std::pair<std::string, int> &right){ 
        return left.second > right.second; 
    });

    std::for_each(byValue.begin(), byValue.end(), [](const std::pair<std::string, int> &entry){ std::cout << entry.first << " " << entry.second << "\n"; });
    
    // get top 3 elements
    std::vector<std::pair<std::string, int>> firstThree(byValue.begin(), byValue.begin() + 3);

    auto value = std::accumulate(firstThree.begin(), firstThree.end(), 1, multiply);
    std::cout << "Top 3 elements product: " << value << std::endl;

    // last 3 elements
    std::vector<std::pair<std::string, int>> lastThree(byValue.end() - 3, byValue.end());
    value = std::accumulate(lastThree.begin(), lastThree.end(), 1, multiply);
    std::cout << "Last 3 elements product: " << value << std::endl;
}