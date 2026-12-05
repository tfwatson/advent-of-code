#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

void generatePermutations(const std::unordered_set<char>& letters, const int size, 
    std::string& workingString, std::vector<std::string>& permutations)
{
    // Base case of permutation of size `size`, valid to add to list now
    if (workingString.length() == size)
    {
        permutations.push_back(workingString);
        return;
    }

    // DFS search through "permutations of size `size` from `letters` alphabet" tree
    for (char letter : letters)
    {
        workingString.push_back(letter);
        generatePermutations(letters, size, workingString, permutations);
        workingString.pop_back();
    }
}

bool checkPermutation(const std::string& barcode, const std::string& permutation)
{
    // Check each letter of barcode against permutation to see if it's a valid pattern
    int permutationIdx = 0;
    for (size_t i = 0; i < barcode.size(); ++i)
    {
        // Mismatching letter between permutation and barcode means not a valid pattern
        if (barcode[i] != '?' && barcode[i] != permutation[permutationIdx])
        {
            return false;
        }

        // Update permutation index and wrap to 0 if we hit end of it
        ++permutationIdx;
        if (permutationIdx == permutation.size())
        {
            permutationIdx = 0;
        }
    }
    // Pattern must have matched if making it through the whole loop
    return true;
}

int main()
{
    // Open input file
    std::ifstream file("example.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
        return 1;
    }

    // Setup needed variables
    int runningTotal = 0;
    std::unordered_set<char> letters;
    std::vector<std::string> permutations;
    std::string workingString;

    // Facts relevant to approach:
    //      1. Min pattern will only contain letters already in barcode (except for all ? case)
    //          Adding another unique letter would only make pattern longer when it doesn't have to be
    //      2. Size of min pattern will be between # of unique letters in barcode and the size of the barcode
    //          letters.size() <= pattern.size() <= barcode.size()
    //          Can be proved by counterexamples for each bound
    // Work through each barcode as we're going through file
    std::string barcode;
    while (std::getline(file, barcode))
    {
        // Determine all unique letters in barcode, not include ?
        for (char letter : barcode)
        {
            if (letter != '?')
            {
                letters.insert(letter);
            }
        }

        // Find minimum pattern size and add to running total
        // Search through all permutations in size ascending order, guaranteeing first one we find is min
        int patternSize = 0;
        for (int i = letters.size(); i <= barcode.size(); ++i)
        {
            // If all ? or only 1 letter exists in barcode, pattern is just 1 letter
            if (i <= 1)
            {
                patternSize = 1;
                break;
            }

            // Generate all permutations of size i using letters we've seen and check all validity
            generatePermutations(letters, i, workingString, permutations);
            for (const std::string& permutation : permutations)
            {
                // Early out if we find permutation that works
                if (checkPermutation(barcode, permutation))
                {
                    patternSize = i;
                    break;
                }
            }

            // Clear for next iteration of i
            permutations.clear();

            // Early out if we found min pattern size
            if (patternSize > 0)
            {
                break;
            }
        }
        runningTotal += patternSize;
        
        // Clear for next barcode
        letters.clear();
    }
    file.close();
    std::cout << "Sum of minimum pattern sizes for all barcodes: " << runningTotal << std::endl;
}