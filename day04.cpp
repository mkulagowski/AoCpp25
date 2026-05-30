#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <optional>
#include <functional>

constexpr int DAY = 4;

using InputType = Grid<bool>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    const size_t rows = data.size();
    const size_t cols = data.front().size();
    std::vector<bool>&& boolVals = data
        | std::views::join
        | std::views::transform([](const auto& ch) { return ch == '@'; })
        | std::ranges::to<std::vector>();

    return InputType(rows, cols, std::move(boolVals));
}

auto accessPaperRolls(InputType& paperRollsGrid) -> int {
    auto neighbourCountGrid = paperRollsGrid.createCountGrid();
    int paperAccessed = 0;
    for (size_t y = 0; y < neighbourCountGrid.rows(); ++y) {
            for (size_t x = 0; x < neighbourCountGrid.cols(); ++x) {
                const auto hasPaper = paperRollsGrid.get(x, y).value_or(false);
                if (hasPaper && neighbourCountGrid.get(x, y).value_or(0) < 4) {
                    paperRollsGrid.set(x, y, false);
                    paperAccessed++;
                }
            }
        }
    return paperAccessed;
}

auto part1(const InputType& paperRollsGrid) -> std::string {
    auto paperRollsGridCopy = paperRollsGrid;
    int result = accessPaperRolls(paperRollsGridCopy);
    return std::to_string(result);
}

auto part2(InputType&& paperRollsGrid) -> std::string {
    auto paperRemoved = 0;
    auto paperRemovedThisRound = 0;
    do {
        paperRemovedThisRound = accessPaperRolls(paperRollsGrid);
        paperRemoved += paperRemovedThisRound;
    } while (paperRemovedThisRound > 0);
    
    return std::to_string(paperRemoved);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
