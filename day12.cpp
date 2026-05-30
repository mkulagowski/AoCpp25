#include "utils.h"

constexpr int DAY = 12;

constexpr auto SHAPE_SIZE = 3;

struct Region {
    size_t m_width, m_height;
    std::vector<size_t> m_shapesQuantities;

    auto getEffectiveArea() const -> size_t {
        auto effectiveWidth = m_width - m_width % SHAPE_SIZE;
        auto effectiveHeight = m_height - m_height % SHAPE_SIZE;
        return effectiveWidth * effectiveHeight;
    }

    auto getShapesArea() const -> size_t {
        return std::ranges::fold_left(m_shapesQuantities, 0, [](size_t acc, size_t qty) { return acc + qty * SHAPE_SIZE * SHAPE_SIZE; });
    }
};
using InputType = std::vector<Region>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    return data
        | std::views::filter([](const auto& line) { return line.contains('x'); })
        | std::views::transform([](const auto& line) {
            auto [dims, figNumsStr] = split_once(line, ':');
            auto [w, h] = split_once(dims, 'x');
            auto figNums = trim(figNumsStr, ' ')
                | std::views::split(' ')
                | std::views::filter([](const auto& r) { return !std::ranges::empty(r); })
                | std::views::transform([](const auto& r) { return std::stoull(std::ranges::to<std::string>(r)); })
                | std::ranges::to<std::vector<size_t>>();
            return Region{std::stoull(std::string(w)), std::stoull(std::string(h)), std::move(figNums)};
        })
        | std::ranges::to<std::vector>();
}
auto part1(const InputType& data) -> std::string {
    auto result = std::ranges::count_if(data, [](const auto& region) {
        return region.getShapesArea() <= region.getEffectiveArea();
    });

    return std::to_string(result);
}

auto part2(InputType&&) -> std::string {
    return "Last day finished!";
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
