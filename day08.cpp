#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <map>
#include <unordered_map>
#include <print>
#include <cmath>

constexpr int DAY = 8;
using CoordType = int64_t;
using Coords = std::tuple<CoordType, CoordType, CoordType>;
using CoordsPair = std::pair<Coords, Coords>;
using InputType = std::vector<Coords>;

struct coordshash {
public:
  template <typename T>
  std::size_t operator()(const std::tuple<T, T, T> &x) const
  {
    return std::hash<T>()(std::get<0>(x)) ^ std::hash<T>()(std::get<1>(x)) ^ std::hash<T>()(std::get<2>(x));
  }
};

template <typename T, typename RANGE>
auto to_tuple3(const RANGE& range) -> std::tuple<T, T, T>
{
    auto parts = range | std::ranges::to<std::vector>();
    return std::make_tuple(parts[0], parts[1], parts[2]);
}

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    auto ret = data
        | std::views::join_with(',')
        | std::views::lazy_split(',')
        | std::views::transform([](const auto& splitRange) { return std::ranges::to<std::string>(splitRange); })
        | std::views::transform([](const auto& splitStr) { return std::stoll(splitStr); })
        | std::views::chunk(3)
        | std::views::transform([](const auto& chunk) { return to_tuple3<CoordType>(chunk); })
        | std::ranges::to<std::vector>();
    return ret;
}

auto dist(const Coords& a,
          const Coords& b) -> double {
    auto dx = std::get<0>(a) - std::get<0>(b);
    auto dy = std::get<1>(a) - std::get<1>(b);
    auto dz = std::get<2>(a) - std::get<2>(b);
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}

using DistanceAndCoordsPair = std::pair<double, CoordsPair>;
using DistanceAndCoordsPairList = std::vector<DistanceAndCoordsPair>;
auto closestDistPairsAsc(const InputType& data) -> DistanceAndCoordsPairList {
    auto closestPairs = std::views::iota(size_t{0}, data.size())
        | std::views::transform([&](size_t i) {
            return std::views::iota(i + 1, data.size())
            | std::views::transform([&data, i](size_t j) {
                const auto d = dist(data[i], data[j]);
                return std::make_pair(d, std::make_pair(data[i], data[j]));
            });
        })
        | std::views::join
        | std::ranges::to<std::vector>();

    std::ranges::sort(closestPairs, {}, &decltype(closestPairs)::value_type::first);
    return closestPairs;
}

using CircuitId = int;
using CoordsToCircuitMap = std::unordered_map<Coords, CircuitId, coordshash>;
using CircuitToCoordsMap = std::unordered_map<CircuitId, std::vector<Coords>>;
auto connectCircuits(const DistanceAndCoordsPairList& closestPairs, CoordsToCircuitMap& coordsToCircuit, CircuitToCoordsMap& circuitToCoords, bool stopAtSingleCircuit) -> CoordsPair {
    CircuitId lastCircuitId = static_cast<CircuitId>(circuitToCoords.size());
    for (const auto& [d, coords] : closestPairs) {
        const auto& [a, b] = coords;
        // CASE 1: both coords already in same circuit, do nothing
        if (coordsToCircuit.contains(a) && coordsToCircuit.contains(b) && coordsToCircuit[a] == coordsToCircuit[b])
            continue;

        // CASE 2: both coords in different circuits, merge circuits
        if (coordsToCircuit.contains(a) && coordsToCircuit.contains(b)) {
            const auto oldCircuitId = coordsToCircuit[b];
            const auto newCircuitId = coordsToCircuit[a];
            auto&& oldCircuit = circuitToCoords.extract(oldCircuitId);
            for (const auto& coord : oldCircuit.mapped()) {
                coordsToCircuit[coord] = newCircuitId;
            }
            circuitToCoords[newCircuitId].append_range(std::move(oldCircuit).mapped());
        // CASE 3: one of the coords in a circuit, add the other coord to that circuit
        } else if (coordsToCircuit.contains(a)) {
            const auto newCircuitId = coordsToCircuit[a];
            coordsToCircuit[b] = newCircuitId;
            circuitToCoords[newCircuitId].push_back(b);
        // CASE 3: one of the coords in a circuit, add the other coord to that circuit
        } else if (coordsToCircuit.contains(b)) {
            const auto newCircuitId = coordsToCircuit[b];
            coordsToCircuit[a] = newCircuitId;
            circuitToCoords[newCircuitId].push_back(a);
        // CASE 4: neither coord in a circuit, create new circuit with these coords
        } else {
            coordsToCircuit[a] = lastCircuitId;
            coordsToCircuit[b] = lastCircuitId;
            circuitToCoords[lastCircuitId] = {a, b};
            lastCircuitId++;
        }

        if (stopAtSingleCircuit && circuitToCoords.size() == 1)
            return std::make_pair(a, b);
    }

    return {};
}

auto part1(const InputType& data) -> std::string {
    auto closestPairsAsc = closestDistPairsAsc(data);
    // Part1 requires only first 1000 connections
    closestPairsAsc.resize(1000);

    CoordsToCircuitMap coordsToCircuit;
    CircuitToCoordsMap circuitToCoords;
    connectCircuits(closestPairsAsc, coordsToCircuit, circuitToCoords, false);

    auto circuitSizesDesc = circuitToCoords
        | std::views::values
        | std::views::transform([](const auto& coords) { return coords.size(); });

    // This copies only the top 3 biggest sizes and doesn't require us to store the whole range.
    std::array<size_t, 3> top3{};
    std::ranges::partial_sort_copy(circuitSizesDesc, top3, std::greater<>{});

    auto result = std::ranges::fold_left(top3, uint64_t{1}, std::multiplies<>());
    return std::to_string(result);
}

auto part2(InputType&& data) -> std::string {
    auto closestPairsAsc = closestDistPairsAsc(data);

    CoordsToCircuitMap coordsToCircuit;
    CircuitToCoordsMap circuitToCoords;
    // Each coord has its own circuit and we iterate until all circuits merge into 1
    for (int i = 0; i < data.size(); i++) {
        coordsToCircuit[data[i]] = i;
        circuitToCoords[i] = {data[i]};
    }

    auto [a, b] = connectCircuits(closestPairsAsc, coordsToCircuit, circuitToCoords, true);
    auto result = std::get<0>(a) * std::get<0>(b);
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
