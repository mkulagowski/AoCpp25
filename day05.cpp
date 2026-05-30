#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <functional>

constexpr int DAY = 5;

using Ingredient = uint64_t;
auto to_ingredient(const std::string& ingredient) -> Ingredient {
    return std::stoull(ingredient);
}

class IngredientRange {
public:
    IngredientRange(Ingredient minVal, Ingredient maxVal)
        : m_minVal(minVal)
        , m_maxVal(maxVal)
    {
    }

    auto contains(const Ingredient& ingredient) const -> bool {
        return ingredient >= m_minVal && ingredient <= m_maxVal;
    }

    auto merge(const IngredientRange& other) -> void {
        m_minVal = std::min(m_minVal, other.m_minVal);
        m_maxVal = std::max(m_maxVal, other.m_maxVal);
    }

    auto size() const -> size_t {
        return m_maxVal - m_minVal + 1;
    }

    static auto from_string(const std::string& rangeStr) -> IngredientRange {
        const auto splitPos = rangeStr.find('-');
        auto from = to_ingredient(rangeStr.substr(0, splitPos));
        auto to = to_ingredient(rangeStr.substr(splitPos + 1));
        return IngredientRange{from, to};
    }

    Ingredient m_minVal;
    Ingredient m_maxVal;
};

struct IngredientDb {
    std::vector<IngredientRange> freshIngredientRanges;
    std::vector<Ingredient> ingredients;
};

using InputType = IngredientDb;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    auto ranges = data
        | std::views::take_while(std::not_fn(&std::string::empty))
        | std::views::transform(IngredientRange::from_string)
        | std::ranges::to<std::vector>();

    auto ingredients = data
        | std::views::drop(ranges.size() + 1)
        | std::views::transform(to_ingredient)
        | std::ranges::to<std::vector>();
        
    return {std::move(ranges), std::move(ingredients)};
}
auto part1(const InputType& ingredientDb) -> std::string {

    auto freshIngredientIndicators = ingredientDb.ingredients
        | std::views::transform([&](const auto& ingredient) {
                return std::ranges::any_of(ingredientDb.freshIngredientRanges, [&](const auto& range) { return range.contains(ingredient); });
            }
        );

    auto result = std::ranges::fold_left_first(freshIngredientIndicators, std::plus<>()).value_or(0);
    return std::to_string(result);
}

auto areRangesOverlapping(const IngredientRange& a, const IngredientRange& b) -> bool {
    return  b.m_minVal <= a.m_maxVal && b.m_maxVal >= a.m_minVal;
}

auto part2(InputType&& lines) -> std::string {
    auto& sortedRanges = lines.freshIngredientRanges;
    std::ranges::sort(sortedRanges, {}, &IngredientRange::m_minVal);
    
    auto mergedRanges = std::vector<IngredientRange>{};
    mergedRanges.reserve(sortedRanges.size());
    for (const auto& range : sortedRanges) {
        if (mergedRanges.empty() || !areRangesOverlapping(mergedRanges.back(), range)) {
            mergedRanges.push_back(range);
        } else {
            mergedRanges.back().merge(range);
        }
    }
    
    auto result = std::ranges::fold_left(mergedRanges | std::views::transform(&IngredientRange::size), uint64_t{0}, std::plus<>());
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
