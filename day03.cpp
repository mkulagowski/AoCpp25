#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>

constexpr int DAY = 3;
using InputType = std::vector<std::vector<uint8_t>>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    const auto lineSize = data.front().size();
    return data
        | std::views::all
        | std::views::join
        | std::views::transform([](const auto& ch) { return static_cast<uint8_t>(ch - '0'); })
        | std::views::chunk(lineSize)
        | std::ranges::to<InputType>();
}

auto findMaxTwoBatteriesFromLeft(const std::vector<uint8_t>& bank) -> int {
    std::vector<int> maxFromLeft;
    maxFromLeft.resize(bank.size());
    maxFromLeft.front() = bank.front();
    for (int i = 1; i < bank.size(); ++i) {
        int val = bank[i];
        maxFromLeft[i] = std::max(maxFromLeft[i - 1], val);
    }

    std::vector<int> maxFromRight;
    maxFromRight.resize(bank.size());
    maxFromRight.back() = bank.back();
    for (size_t i = bank.size() - 1; i > 0; --i) {
        int val = bank[i - 1];
        maxFromRight[i - 1] = std::max(maxFromRight[i], val);
    }

    auto createNumber = [](auto first, auto second) {
        return (10 * first) + second;
    };
    auto maxElem = [](auto a, auto b) { return std::max(a, b); };
    auto firstDigitsView = std::views::take(maxFromLeft, bank.size() - 1);
    auto secondDigitsView = std::views::drop(maxFromRight, 1);
    auto zippedView = std::views::zip_transform(createNumber, firstDigitsView, secondDigitsView);

    return std::ranges::fold_left(zippedView, 0, maxElem);
}

auto findMaxNBatteriesFromLeft(const std::vector<uint8_t>& bank, int numOfBatteries) -> uint64_t {
    size_t prevIdx = 0;
    size_t currIdx = 0;
    uint64_t max = 0;
    for (int limit = numOfBatteries - 1; limit >= 0; --limit) {
        uint8_t val = 0;
        for (size_t i = prevIdx; i < bank.size() - limit; ++i) {
            if (bank[i] > val) {
                val = bank[i];
                currIdx = i;
            }
        }
        prevIdx = currIdx + 1;
        max += static_cast<uint64_t>(val * std::pow(10, limit));
    }
    return max;
}

auto part1(const InputType& batteryBanks) -> std::string {
    int result = std::ranges::fold_left_first(
        batteryBanks | std::views::transform(findMaxTwoBatteriesFromLeft),
        std::plus{}
    ).value_or(0);

    return std::to_string(result);
}

auto part2(InputType&& batteryBanks) -> std::string {
    auto getMaxBatteryFromBank = [](const auto& bank) {
        return findMaxNBatteriesFromLeft(bank, 12);
    };

    uint64_t result = std::ranges::fold_left_first(
        batteryBanks | std::views::transform(getMaxBatteryFromBank),
        std::plus{}
    ).value_or(0);

    return std::to_string(result);
}

int main() {
    auto input = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(input));
    std::println("Part 2: {}", part2(std::move(input)));
    return 0;
}
