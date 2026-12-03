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

    // Map chars to positions
    std::unordered_map<char, int> charToPos = {
        {'r', 1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6},
    };

    // Compute total distance of program
    int totalDistance = 0;
    char currentPos = 'r';
    for (char pos : program)
    {
        // Distance from current pos to new pos
        // If distance negative (going from higher pos to lower pos; ex. v -> r), offset distance by 6 (d_r - d_v = 1 - 6 = -5 -> -5 + 6 = 1)
        int distance = charToPos[pos] - charToPos[currentPos];
        if (distance <= 0)
        {
            distance += 6;
        }

        // Update total distance and current pos
        totalDistance += distance;
        currentPos = pos;
    }
    std::cout << "Total distance travelled by robot under this program: " << totalDistance << std::endl;
}