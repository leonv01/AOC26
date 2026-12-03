#include <vector>
#include <string>
#include <iostream>

#include "tools/file_reader.hpp"

static int findSquare(std::vector<std::string> &data, int row, int col)
{
    int rowSearch = row;
    int colSearch = col + 1;

    int count = 0;

    for (; rowSearch < data.size(); rowSearch++)
    {
        for (; colSearch < data[rowSearch].length(); colSearch++)
        {
            if (data[rowSearch][colSearch] == '#')
            {
                int width = colSearch - col;
                int height = rowSearch - row;

                if (width <= 0) continue;

                // if height != 0 -> irrelevant
                if (height != 0) continue;

                // if height == 0 -> possible right corner
                else 
                {
                    if (
                        (row + width) < data.size() && (col + width) < data[row + width].length() 
                    )
                    {
                        // check if non-rotated
                        if (
                            data[row + width][col] == '#' && 
                            data[row + width][col + width] == '#'
                        )
                        {
                            count++;
                        }
                    }
                }
            }
        }
        colSearch = 0;
    }

    return count;
}

static int findRotatedSquare(std::vector<std::string> &data, int row, int col)
{
    int rowSearch = row;
    int colSearch = col + 1;

    int count = 0;

    for (; rowSearch < data.size(); rowSearch++)
    {
        for (; colSearch < data[rowSearch].length(); colSearch++)
        {
            if (data[rowSearch][colSearch] == '#')
            {
                int width = colSearch - col;
                int height = rowSearch - row;

                if (width <= 0) continue;

                // if height != 0 -> rotated or irrelevant
                if (height != 0)
                {
                    int v3x = col - height;
                    int v3y = row + width;
                    int v4x = colSearch - height;
                    int v4y = rowSearch + width;

                    if (
                        (v3y >= 0 && v3y < data.size() &&
                        v3x >= 0 && v3x < data[v3y].length() &&
                        data[v3y][v3x] == '#') && 
                        (v4y >= 0 && v4y < data.size() &&
                        v4x >= 0 && v4x < data[v4y].length() &&
                        data[v4y][v4x] == '#')
                    )
                    {
                        count++;
                    }
                }
                // if height == 0 -> possible right corner
                else 
                {
                    if (
                        (row + width) < data.size() && (col + width) < data[row + width].length() 
                    )
                    {
                        // check if non-rotated
                        if (
                            data[row + width][col] == '#' && 
                            data[row + width][col + width] == '#'
                        )
                        {
                            count++;
                        }
                    }
                }
            }
        }
        colSearch = 0;
    }
    

    return count;
}

int main(void)
{
    auto data = std::vector<std::string>();
    const char squareSymbol = '#';

    FileData::readFile("input/input_day3.txt", data); 
    int sum1 = 0;    
    int sum2 = 0;    
    for (int row = 0; row < data.size(); row++)
    {
        for (int col = 0; col < data[row].length(); col++)
        {
            if (data[row][col] == squareSymbol)
            {
                sum1 += findSquare(data, row, col);
                sum2 += findRotatedSquare(data, row, col);
            }
        }
        
    }

    std::cout << sum1 << "\n";
    std::cout << sum2 << "\n";

}