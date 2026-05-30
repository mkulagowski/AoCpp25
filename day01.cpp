#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>

constexpr int DAY = 1;
using InputType = std::vector<int32_t>;

auto parseLine(const std::string& line) -> int32_t {
    if (line.empty()) return 0;
    
    int sign = (line.front() == 'L') ? -1 : 1;
    int value = std::stoi(line.substr(1));
    
    return sign * value;
}

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    return data | std::views::transform(&parseLine) | std::ranges::to<std::vector>();
}

auto part1(const InputType& data) -> std::string {
    int sum = 50;
    int count = 0;
    
    for (const auto& num : data) {
        sum += num;
        if (sum % 100 == 0) {
            count++;
        }
    }
    
    return std::to_string(count);
}

auto part2(InputType&& data) -> std::string {
    int sum = 50;
    int count = 0;
    
    for (const auto& num : data) {
        const int32_t sign = (num > 0) ? 1 : -1;
        for (int i = 0; i < std::abs(num); ++i) {
            sum += sign;
            if (sum % 100 == 0) {
                count++;
            }
        }
    }
    
    return std::to_string(count);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
