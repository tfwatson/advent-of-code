#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

int main()
{
    // Map of ID to frequency
    std::unordered_map<int, int> idToFrequeny;

    // Open input file
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
        return 1; 
    }

    // Read each line, convert to number, & update ID frequencies
    std::string line;
    while(std::getline(file, line))
    {
        int id = std::stoi(line);
        ++idToFrequeny[id];
    }

    // Close file when done with it
    file.close();

    // Add all ID-frequency pairs to max-heap key'd on frequency, popping max element while heap over size 3
    auto comparator = [](std::pair<int, int> a, std::pair<int, int> b) -> bool { return a.second < b.second; };
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(comparator)> pq(comparator);
    for (auto keyVal : idToFrequeny)
    {
        pq.push(keyVal);
        while (pq.size() > 3)
        {
            pq.pop();
        }
    }

    // Compute product of bottom 3 least frequent IDs
    int product = 1;
    while (pq.size() > 0)
    {
        product *= pq.top().first;
        pq.pop();
    }
    std::cout << "Product of the 3 least frequent IDs: " << product << std::endl;
}