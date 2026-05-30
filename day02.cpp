#include "utils.h"
#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

constexpr int DAY = 2;
using InputType = std::vector<std::pair<uint64_t, uint64_t>>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day).front();
    return data | std::views::split(',')
        | std::views::transform([](const auto& range) {
            std::vector<uint64_t> rangePair = range
                | std::views::split('-')
                | std::views::transform([](const auto& splitRange) {return std::ranges::to<std::string>(splitRange);})
                | std::views::transform([](const auto& splitStr) { return std::stoull(splitStr); })
                | std::ranges::to<std::vector>();
            return std::make_pair(rangePair.front(), rangePair.back());
        })
        | std::ranges::to<std::vector>();
}

auto isInvalid(uint64_t num) {
    auto numStr = std::string_view{std::to_string(num)};
    if (numStr.size() % 2 != 0)
        return false;

    auto midpoint = numStr.size() / 2;
    return numStr.substr(0, midpoint) == numStr.substr(midpoint, midpoint);
}

auto isSuperInvalid(uint64_t num) {
    auto numStr = std::string_view{std::to_string(num)};
    if (numStr.size() <= 1)
        return false;

    // biggest part can be midpoint
    auto midpoint = numStr.size() / 2;
    for (uint32_t size = 1; size < midpoint + 1; ++size) {

        if (numStr.size() % size != 0)
            continue;

        auto currPrefix = numStr.substr(0, size);
        bool allMatch = true;
        for (uint32_t j = size; j <= numStr.size() - size; j += size) {
            auto currSlice = numStr.substr(j, size);
            if (currSlice != currPrefix) {
                allMatch = false;
                break;
            }
        }
        if (allMatch)
            return allMatch;
    }

    return false;
}

auto getInvalidSum(const InputType& lines, auto&& filterFunc) {
    return std::ranges::fold_left_first(
        lines | std::views::transform([](const auto& pair) { return std::ranges::iota_view(pair.first, pair.second + 1); })
              | std::views::join
              | std::views::filter(filterFunc)
        , std::plus{}).value_or(0);
}

auto part1(const InputType& lines) -> std::string {
    auto result = getInvalidSum(lines, [](uint64_t num) { return isInvalid(num); });
    return std::to_string(result);
}

auto part2(InputType&& lines) -> std::string {
    auto result = getInvalidSum(std::move(lines), [](uint64_t num) { return isSuperInvalid(num); });
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));

    return 0;
}
