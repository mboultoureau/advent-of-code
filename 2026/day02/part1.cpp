#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <unordered_map>

int calculate_distance(std::string& program)
{
    int distance{};
    int current{};

    std::unordered_map<char, int> indexes{
      { 'r', 0 },
      { 'o', 1 },
      { 'y', 2 },
      { 'g', 3 },
      { 'b', 4 },
      { 'v', 5 }
    };

    for (const char c : program)
    {
        if (current < indexes[c])
        {
            distance += indexes[c] - current;
        }
        else
        {
            distance += indexes[c] + (6 - current);
        }


        current = indexes[c];
    }

    return distance;
}

int main()
{
    std::ifstream file{ "input.txt" };
    std::string program{ std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };

    std::cout << "Distance: " << calculate_distance(program) << std::endl;
}
