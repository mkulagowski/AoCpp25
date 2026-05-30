#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <unordered_set>

constexpr int DAY = 7;
using InputType = std::pair<Grid<bool>, std::pair<size_t, size_t>>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    auto h = data.size();
    auto w = data.front().size();
    auto inputData = Grid<bool>{h, w, false};
    auto startPoint = std::pair<size_t, size_t>{0, 0};
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const auto ch = data[y][x];
            if (ch == '^') {
                inputData.set(x, y, true);
            } else if (ch == 'S') {
                startPoint = {x, y};
            }
        }
    }

    return std::make_pair(std::move(inputData), std::move(startPoint));
}
auto part1(const InputType& data) -> std::string {
    uint64_t result = 0;
    const auto& [grid, start] = data;

    std::unordered_set<std::pair<size_t, size_t>> toVisit;
    toVisit.insert(start);
    while (!toVisit.empty() && toVisit.begin()->second < grid.rows()) {
        std::unordered_set<std::pair<size_t, size_t>> nextToVisit;
        for (auto &[x, y] : toVisit) {
            if (grid.get(x, y + 1).value_or(false)) {
                nextToVisit.insert({x - 1, y + 1});
                nextToVisit.insert({x + 1, y + 1});
                result++;
            } else {
                nextToVisit.insert({x, y + 1});
            }
        }
        toVisit = std::move(nextToVisit);
    }
    
    return std::to_string(result);
}

auto dfs(const auto& grid, size_t x, size_t y, std::unordered_map<std::pair<size_t, size_t>, uint64_t>& memo) -> uint64_t {
    if (memo.contains({x, y})) {
        return memo[{x, y}];
    }
    
    if (y >= grid.rows() - 1) {
        memo[{x, y}] = 1;
        return 1;
    }

    auto cell = grid.get(x, y + 1);
    if (!cell.has_value()) {
        memo[{x, y}] = 0;
        return 0;
    }
    auto val  = uint64_t{0};
    if (cell.value()) {
        val = dfs(grid, x - 1, y + 1, memo) + dfs(grid, x + 1, y + 1, memo);
    } else {
        val = dfs(grid, x, y + 1, memo);
    }
    memo[{x, y}] = val;
    return val;
}

auto part2(InputType&& data) -> std::string {
    uint64_t result = 0;
    const auto& [grid, start] = data;
    std::unordered_map<std::pair<size_t, size_t>, uint64_t> memo;
    result = dfs(grid, start.first, start.second, memo);
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
