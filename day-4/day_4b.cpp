#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // Open input file
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
        return 1;
    }

    // Add all lines to one string
    std::string barcode;
    std::string line;
    while (std::getline(file, line))
    {
        barcode += line;
    }
    file.close();

    // Setup necessary variables
    int minPatternSize = 0;
    std::vector<int> chunkIndexes;
    std::string pattern;

    // A pattern of size n will be followed immediately by itself
    // We know the pattern starts at index 0, so if the pattern is valid then it will start again at index n
    // And again at index 2n, 3n, ... all the way until we hit the end of the string
    // We can setup pointers at all of these locations, compare values to the hypothetical pattern,
    //      and determine if it holds up to that index
    // If so, move all of the pointers to their next indexes and repeat
    // If not, we know a pattern of size n doesn't exist, so repeat above for n + 1
    // If all pointers reach end of chunks, then the pattern holds, and we return n as the min pattern size
    // Guaranteed to be min since we search in ascending order
    for (int i = 1; i <= barcode.size(); ++i)
    {
        // Get the pattern to be tested based on i
        pattern = barcode.substr(0, i);

        // Get all indexes where a pattern of size i would start in the barcode
        int chunkStart = i;
        while (chunkStart < barcode.size())
        {
            chunkIndexes.push_back(chunkStart);
            chunkStart += i;
        }

        // Assuming the pattern is true until we hit a case where it's not
        // j is the offset of each chunk pointer
        //      ex. j = 2 means the char at index 2 of each of our chunks
        bool patternValid = true;
        for (int j = 0; j < i; ++j)
        {
            // Loop through all of the chunks and check char at offset j against the pattern at j
            for (int chunk : chunkIndexes)
            {
                int chunkIndex = chunk + j;
                if (chunkIndex >= barcode.size())
                {
                    // Make sure we don't go out of bounds for case when barcode.size() % i != 0
                    continue;
                }
                else if (pattern[j] == '?' && barcode[chunkIndex] != '?')
                {
                    // If we hit a point where we have a wildcard in the pattern but a letter in a chunk,
                    //      we have to modify the pattern to have the wildcard act as that letter
                    //      for the rest of the pattern check. We can't have the same wildcard act as different
                    //      letters for different chunks
                    pattern[j] = barcode[chunkIndex];
                }
                else if (pattern[j] != '?' && barcode[chunkIndex] == '?')
                {
                    // Wildcard in chunk becomes whatever the pattern is at that point
                    continue;
                }
                else if (pattern[j] == barcode[chunkIndex])
                {
                    // Pattern and chunk match up at offset j
                    continue;
                }
                else
                {
                    // Mismatch between pattern and chunk, pattern no longer holds
                    patternValid = false;
                    break;
                }
            }

            // If we found size i to be invalid, break out of offset loop for this size to move on
            if (!patternValid)
            {
                break;
            }
        }

        // If we still have a valid pattern after checking, i is the min pattern size
        if (patternValid)
        {
            minPatternSize = i;
            break;
        }

        // Clean up for next iteration
        chunkIndexes.clear();
        pattern.clear();
    }
    std::cout << "Minimum pattern size for mega barcode: " << minPatternSize << std::endl;
}