#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main()
{
    // Open input file
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
        return 1; 
    }

    // Obtain robot's program as one line of text and close input file
    std::string program;
    std::getline(file, program);
    file.close();

    // Add an extra 'r' as starting point
    program = "r" + program;

    // Map chars to positions
    std::unordered_map<char, int> charToPos = {
        {'r', 1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6},
    };

    // Character counts
    std::unordered_map<char, int> charToCount;
    for (char c : program)
    {
        charToCount[c] += 1;
    }

    // Compute total distance of program
    int totalDistance = 0;
    char currentPos = 'r';
    while (true)
    {
        // If we have x same chars, there's x - 1 distances of 6 between them
        // Compute distance among run of same characters
        totalDistance += 6 * (charToCount[currentPos] - 1);
        charToCount.erase(currentPos);

        // Check if no more positions to process
        if (charToCount.empty())
        {
            break;
        }

        // Determine new pos to move to by choosing one that has max distance from current pos
        // Add transition distance to total and repeat above process for new pos
        char oldPos = currentPos;
        int newPosDistance = 0;
        for (auto it = charToCount.begin(); it != charToCount.end(); ++it)
        {
            int distance = charToPos[it->first] - charToPos[oldPos];
            if (distance <= 0)
            {
                distance += 6;
            }

            if (distance > newPosDistance)
            {
                currentPos = it->first;
                newPosDistance = distance;
            }
        }
        totalDistance += newPosDistance;
    }
    std::cout << "Total distance travelled by robot under maximum program: " << totalDistance << std::endl;
}