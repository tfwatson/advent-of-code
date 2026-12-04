#include <fstream>
#include <iostream>
#include <string>
#include <set>
#include <utility>

int main()
{
    // Open input.txt
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
    }

    // Setup variables needed for counting
    int numSquares = 0;
    std::set<std::pair<int, int>> treePositons;
    
    // Extract tree positons from input
    int row = 0;
    std::string line;
    while (std::getline(file, line))
    {
        for (int col = 0; col < line.size(); ++col)
        {
            if (line[col] == '#')
            {
                // Using x-y coordinates (x+ left, y+ down)
                treePositons.insert({col, row});
            }
        }
        ++row;
    }
    file.close();

    // Find squares by picking top left and top right point and see if points to make valid square exist
    for (auto topLeft : treePositons)
    {
        for (auto topRight : treePositons)
        {
            // Don't compare same points
            if (topLeft == topRight)
            {
                continue;
            }

            // Calculate horizontal and vertical distances between topLeft and topRight
            // Ignore if topRight is to left of topLeft
            int a = topRight.first - topLeft.first;
            if (a <= 0)
            {
                continue;
            }
            int b = topRight.second - topLeft.second;

            // Based on topLeft and topRight, the following points would have to be the 2 remaining points
            auto bottomLeft = std::make_pair(topLeft.first - b, topLeft.second + a);
            auto bottomRight = std::make_pair(topLeft.first + a - b, topLeft.second + a + b);

            // bottomRight has to be to right of topLeft
            // bottomLeft has to be to left or directly below topRight (diamond formation edge case)
            if (!(bottomRight.first > topLeft.first && bottomLeft.first <= topRight.first))
            {
                continue;
            }

            // If validated bottomLeft and bottomRight exist in input, we have a square
            if (treePositons.count(bottomLeft) && treePositons.count(bottomRight))
            {
                ++numSquares;
            }
        }
    }
    std::cout << "Number of squares in input: " << numSquares << std::endl;
}