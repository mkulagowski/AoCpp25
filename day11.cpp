#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <print>

constexpr int DAY = 11;
using InputType = std::unordered_map<std::string, std::vector<std::string>>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    auto input = data
        | std::views::transform([](const auto& lineStr) {
            auto [keyStr, valueStr] = split_once(lineStr, ':');
            auto key = std::string(keyStr);
            auto value = trim(valueStr, ' ')
                | std::views::split(' ')
                | std::views::transform([](const auto& c) { return std::ranges::to<std::string>(c); })
                | std::ranges::to<std::vector>();
            return std::make_pair(key, value);
        })
        | std::ranges::to<std::unordered_map>();
    return input;
}

auto countPaths(const InputType& adjacencyMap, const std::string& current, const std::string& target, std::unordered_map<std::string, uint64_t>& memo) -> uint64_t {
    if (current == target) {
        return 1;
    }

    if (memo.contains(current)) {
        return memo[current];
    }

    auto countPathsFn = [&](const auto& x) { return countPaths(adjacencyMap, x, target, memo); };
    auto totalPaths = adjacencyMap.at(current) | std::views::transform(countPathsFn);

    return memo[current] = std::ranges::fold_left(totalPaths, uint64_t{0}, std::plus<>());
}

auto part1(const InputType& data) -> std::string {
    std::unordered_map<std::string, uint64_t> memo;
    uint64_t result = countPaths(data, "you", "out", memo);
    return std::to_string(result);
}

auto part2(InputType&& data) -> std::string {
    uint64_t result = 0;
    data["out"] = {}; // make sure "out" is in the map, so we don't have to check for it in countPaths
    std::unordered_map<std::string, uint64_t> memo;
    auto routes = std::vector<std::vector<std::string>>{
        {"svr", "fft", "dac", "out"},
        {"svr", "dac", "fft", "out"}
    };
    for (const auto& route : routes) {
        auto subres = uint64_t{1};
        for (int i = 0; i < route.size() - 1; ++i) {
            const auto& from = route[i];
            const auto& to = route[i + 1];
            memo.clear();
            auto paths = countPaths(data, from, to, memo);
            subres *= paths;
            if (paths == 0)
                break;
        }
        result += subres;
    }
    
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
