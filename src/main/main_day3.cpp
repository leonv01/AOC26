#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

#include "tools/file_reader.hpp"



struct Square
{
    int offset;
    int width;
    int corners;
};

static int findSquare(std::vector<std::string> &data, int row, int col)
{
    int colSearch = col + 1;
    auto squareList = std::vector<Square>();
    for (; colSearch < data[row].length(); colSearch++)
    {
        if (data[row][colSearch] == '#')
        {
            Square s{.offset=col, .width=colSearch - col, s.corners=2};
            squareList.push_back(s);
        }
    }

    int count = 0;
    for (auto &s : squareList)
    {
        if (s.width > 0)
        {
            if ((row + s.width) < data.size() && (s.offset + s.width) < data[row + s.width].length())
            {
                if (data[row + s.width][s.offset] == '#')
                {
                    s.corners++;
                }
                if (data[row + s.width][s.offset + s.width] == '#')
                {
                    s.corners++;
                }
            }
        }

        if (s.corners == 4)
        {
            count++;
        }
    }

    return count;
}

int main(void)
{
    auto data = std::vector<std::string>();
    const char squareSymbol = '#';

    FileData::readFile("input/input_day3.txt", data); 
    int sum = 0;    
    for (int row = 0; row < data.size(); row++)
    {
        for (int col = 0; col < data[row].length(); col++)
        {
            if (data[row][col] == squareSymbol)
            {
                sum += findSquare(data, row, col);
            }
        }
        
    }

    std::cout << sum << "\n";
}