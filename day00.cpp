#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>

constexpr int DAY = 0;
using InputType = std::vector<std::string>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    return data;
}
auto part1(const InputType& data) -> std::string {
    uint64_t result = 0;
    
    // TODO: Implement part 1
    
    return std::to_string(result);
}

auto part2(InputType&& data) -> std::string {
    uint64_t result = 0;
    
    // TODO: Implement part 2
    
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
