#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <array>
#include <algorithm>

int main()
{
    std::unordered_map<int, std::size_t> ids;

    std::ifstream file{ "input.txt" };
    std::string line;
    int number;

    while (std::getline(file, line))
    {
        number = std::stoi(line);
        ids[number]++;
    }

    std::array<std::pair<int, int>, 3> most_commons;
    std::array<std::pair<int, int>, 3> least_commons
    {
        std::make_pair(0, std::numeric_limits<int>::max()),
        std::make_pair(0, std::numeric_limits<int>::max()),
        std::make_pair(0, std::numeric_limits<int>::max())
    };

    for (const auto [number, count] : ids)
    {
        if (count > most_commons.front().second)
        {
            most_commons[0] = { number, count };
        }

        if (count < least_commons.back().second)
        {
            least_commons[2] = { number, count };
        }

        std::sort(most_commons.begin(), most_commons.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second < b.second;
        });

        std::sort(least_commons.begin(), least_commons.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second < b.second;
        });
    }

    std::cout << "Most commons: " << most_commons[0].first << ", " << most_commons[1].first << ", " << most_commons[2].first << std::endl;
    std::cout << "Most commons Answer: " << most_commons[0].first * most_commons[1].first * most_commons[2].first << std::endl;

    std::cout << "Least commons: " << least_commons[0].first << ", " << least_commons[1].first << ", " << least_commons[2].first << std::endl;
    std::cout << "Least commons Answer: " << least_commons[0].first * least_commons[1].first * least_commons[2].first << std::endl;
}

