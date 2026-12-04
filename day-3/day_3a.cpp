#include <fstream>
#include <iostream>
#include <string>
#include <set>
#include <vector>

int main()
{
    // Open input.txt
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
    }

    // Set up initial variables for tracking
    int numSquares = 0;
    std::set<std::pair<int, int>> seenTrees;
    int row = 0;
    std::vector<int> rowSeenTrees;
    
    // Iterate through every line of input, counting squares as we go
    std::string rowString;
    while (std::getline(file, rowString))
    {
        // Get rid of seen trees from previous row
        rowSeenTrees.clear();

        for (int bottomRight = 0; bottomRight < rowString.size(); ++bottomRight)
        {
            // Ignore non-trees
            if (rowString[bottomRight] == '.')
            {
                continue;
            }

            // For every tree previous to this one, check if 2 upper vertices exist to complete square
            // By iterating rows top to bottom and columns left to right, we're guaranteed to have seen previous
            //      vertices of square containing (row, bottomRight) as the bottom right vertex
            for (int bottomLeft : rowSeenTrees)
            {
                // In a square with bottomLeft and bottomRight as the respective vertices, the top vertices should be
                //      the distance between bottomRight and bottomLeft above both of them respectively
                int distance = bottomRight - bottomLeft;
                if (seenTrees.count({row - distance, bottomLeft}) 
                    && seenTrees.count({row - distance, bottomRight}))
                {
                    ++numSquares;
                }
            }

            // Mark tree seen both overall and within row
            seenTrees.insert({row, bottomRight});
            rowSeenTrees.push_back(bottomRight);
        }

        // Move onto next row
        ++row;
    }
    file.close();
    std::cout << "Number of squares in input: " << numSquares << std::endl;
}