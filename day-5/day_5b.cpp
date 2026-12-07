#include <cstddef>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

void generateNumbers(std::string currentNum, int opsApplied, const std::vector<std::string>& ops,
    std::unordered_set<std::string>& seen, 
    const std::unordered_map<std::string, std::function<std::string(std::string)>>& opToFunc)
{
    if (seen.count(currentNum) > 0 || currentNum.size() > 4)
    {
        return;
    }
    seen.insert(currentNum);

    for (auto op : ops)
    {
        generateNumbers(opToFunc.at(op)(currentNum), opsApplied + 1, ops, seen, opToFunc);
    }
}

int main()
{
     // Open input file
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        std::cout << "Failed to open input.txt!" << std::endl;
        return 1; 
    }

    // Read the line of operations
    std::string opString;
    std::getline(file, opString);
    file.close();

    std::vector<std::string> ops;
    size_t start = 0;
    size_t end = opString.find(' ');
    while (end != std::string::npos)
    {
        ops.push_back(opString.substr(start, end - start));
        start = end + 1;
        end = opString.find(' ', start);
    }
    ops.push_back(opString.substr(start));

    std::unordered_map<std::string, std::function<std::string(std::string)>> opToFunc;
    for (auto op : ops)
    {
        if (op.find("->") != std::string::npos)
        {
            int arrowIdx = op.find("->");
            char firstNum = op[1];
            char secondNum = op[4];
            
            opToFunc[op] = [firstNum, secondNum](std::string currentNum) -> std::string {
                for (size_t i = 0; i < currentNum.size(); ++i)
                {
                    if (currentNum[i] == firstNum)
                    {
                        currentNum[i] = secondNum;
                    }
                }
                return currentNum;
            };
        }
        else if (op.find('*') != std::string::npos)
        {
            int multiplier = op[2] - '0';
            opToFunc[op] = [multiplier](std::string currentNum) -> std::string {
                return std::to_string(std::stoi(currentNum) * multiplier);
            };
        }
        else if (op.find('/') != std::string::npos)
        {
            int divisor = op[2] - '0';
            opToFunc[op] = [divisor](std::string currentNum) -> std::string {
                return std::to_string(std::stoi(currentNum) / divisor);
            };
        }
        else if (op == "[bksp]")
        {
            opToFunc[op] = [](std::string currentNum) -> std::string {
                currentNum.pop_back();
                if (currentNum.size() == 0)
                {
                    currentNum = "0";
                }
                return currentNum;
            };
        }
        else if (op == "[oct]")
        {
            opToFunc[op] = [](std::string currentNum) -> std::string {
                if (currentNum == "0")
                {
                    return currentNum;
                }
                std::string octNum;
                int num = std::stoi(currentNum);
                while (num > 0) {
                    octNum.push_back((num % 8) + '0');
                    num /= 8;
                }
                std::reverse(octNum.begin(), octNum.end());
                return octNum;
            };
        }
        else
        {
            char digit = op[1];
            opToFunc[op] = [digit](std::string currentNum) -> std::string {
                if (currentNum == "0")
                {
                    currentNum[0] = digit;
                }
                else
                {
                    currentNum.push_back(digit);
                }
                return currentNum;
            };
        }
    }

    std::vector<std::string> opSequence;
    std::unordered_set<std::string> seen;
    generateNumbers("0", 0, ops, seen, opToFunc);

    int sum = 0;
    for (auto num : seen)
    {
        sum += std::stoi(num);
    }
    std::cout << sum << std::endl;
}