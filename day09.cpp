#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <ranges>
#include <format>
#include <print>
#include <unordered_set>

constexpr int DAY = 9;

struct Point {
    int64_t x;
    int64_t y;

    static auto fromPair(std::pair<int64_t, int64_t> p) -> Point {
        return Point{p.first, p.second};
    }
};
//using Point = std::pair<int64_t, int64_t>;

class Line {
public:
    Line(Point a, Point b)
        : m_a(a)
        , m_b(b)
        , minX(std::min(a.x, b.x))
        , maxX(std::max(a.x, b.x))
        , minY(std::min(a.y, b.y))
        , maxY(std::max(a.y, b.y))
    {
    }

    auto contains(const Point& p) const -> bool {
        return p.x >= minX && p.x <= maxX && p.y >= minY && p.y <= maxY;
    }

    auto rayCrosses(Point rayOrigin) const -> bool {
        if (isHorizontal())
            return false;
        // edge is vertical: m_a.x == m_b.x
        if (m_a.x >= rayOrigin.x)
            return false; // edge is to the right of (or at) the point

        return rayOrigin.y >= minY && rayOrigin.y <= maxY;
    }

    auto intersects(const Line& other) const -> bool {
        if (isHorizontal() == other.isHorizontal())
            return false;

        const auto& horizontal = isHorizontal() ? *this : other;
        const auto& vertical = isHorizontal() ? other : *this;
        const auto isIntersectingX = vertical.m_a.x > horizontal.minX && vertical.m_a.x < horizontal.maxX;
        const auto isIntersectingY = horizontal.m_a.y > vertical.minY && horizontal.m_a.y < vertical.maxY;

        return isIntersectingX && isIntersectingY;
    }

    auto isHorizontal() const -> bool {
        return m_a.y == m_b.y;
    }

    static auto fromPair(const std::pair<Point, Point>& p) -> Line {
        return Line(p.first, p.second);
    }

    Point m_a, m_b;
    int64_t minX, maxX, minY, maxY;
};

struct to_point_fn {
    auto operator()(const auto& range) const -> Point {
        auto parts = range | std::ranges::to<std::vector>();
        return Point{parts[0], parts[1]};
    }
};
constexpr to_point_fn to_point{};

struct PointHash {
public:
  std::size_t operator()(const Point &p) const
  {
    return std::hash<int64_t>()(p.x) ^ std::hash<int64_t>()(p.y);
  }
};
struct LineHash {
public:
  std::size_t operator()(const Line &x) const
  {
    return PointHash()(x.m_a) ^ PointHash()(x.m_b);
  }
};

class Rect {
public:
    Rect(Point corner1, Point corner2)
        : m_sides{Line(corner1, {corner1.x, corner2.y}),
                  Line({corner1.x, corner2.y}, corner2),
                  Line(corner2, {corner2.x, corner1.y}),
                  Line({corner2.x, corner1.y}, corner1)},
            minX(std::min(corner1.x, corner2.x)),
            maxX(std::max(corner1.x, corner2.x)),
            minY(std::min(corner1.y, corner2.y)),
            maxY(std::max(corner1.y, corner2.y))
    {
    }
    Rect(int64_t x1, int64_t y1, int64_t x2, int64_t y2)
        : m_sides{Line({x1, y1}, {x1, y2}),
                  Line({x1, y2}, {x2, y2}),
                  Line({x2, y2}, {x2, y1}),
                  Line({x2, y1}, {x1, y1})}
    {
    }

    auto area() const -> uint64_t {
        auto dx = static_cast<uint64_t>(maxX - minX) + 1;
        auto dy = static_cast<uint64_t>(maxY - minY) + 1;
        return dx * dy;
    }

    auto intersectsWithPolygon(const std::vector<Line>& polygonLines) const -> bool {
        return std::ranges::any_of(polygonLines, [&](const Line& edge) {
            if (edge.isHorizontal()) {
                return edge.m_a.y > minY && edge.m_a.y < maxY
                    && edge.minX < maxX && edge.maxX > minX;
            } else {
                return edge.m_a.x > minX && edge.m_a.x < maxX
                    && edge.minY < maxY && edge.maxY > minY;
            }
        });
    }

    auto isWithinPolygon(const std::vector<Line>& polygonLines) const -> bool {
        auto middlePoint = Point{(minX + maxX) / 2, (minY + maxY) / 2};
        auto isCrossingRay = std::bind_back(&Line::rayCrosses, middlePoint);
        auto crossCount = std::ranges::count_if(polygonLines, isCrossingRay);
        return crossCount % 2 != 0;
    }

    private:
    std::array<Line, 4> m_sides;
    int64_t minX, maxX, minY, maxY;
};

using InputType = std::vector<Point>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    auto ret = data
        | std::views::join_with(',')
        | std::views::lazy_split(',')
        | std::views::transform([](const auto& splitRange) { return std::ranges::to<std::string>(splitRange); })
        | std::views::transform([](const auto& splitStr) { return std::stoll(splitStr); })
        | std::views::chunk(2)
        | std::views::transform(to_point)
        | std::ranges::to<std::vector>();
    return ret;
}
auto part1(const InputType& data) -> std::string {
    auto areas = std::views::iota(size_t{0}, data.size())
        | std::views::transform([&](size_t i) {
            return std::views::iota(i + 1, data.size())
                | std::views::transform([&data, i](size_t j) {
                    return std::make_pair(data[i], data[j]);
                });
        })
        | std::views::join
        | std::views::filter([](const auto& p) {
            const auto& [a, b] = p;
            return a.x != b.x && a.y != b.y;
        })
        | std::views::transform([](const auto& p) {
            // Create rectangles from pairs
            const auto& [a, b] = p;
            return Rect(a, b);
        })
        | std::views::transform(&Rect::area);

    auto result = std::ranges::max(areas);
    return std::to_string(result);
}

auto part2(InputType&& data) -> std::string {
    // add the last point for polygon lines creation. Would use std::ranges::concat, but its Cpp26
    data.push_back(data.front());
    auto polygonLines = data
        | std::views::pairwise
        | std::views::transform(Line::fromPair)
        | std::ranges::to<std::vector>();
    data.pop_back(); // remove the duplicated point before generating rect candidates

    auto possibleRects = std::views::iota(size_t{0}, data.size())
        | std::views::transform([&](size_t i) {
            return std::views::iota(i + 1, data.size())
                | std::views::transform([&data, i](size_t j) {
                    return std::make_pair(data[i], data[j]);
                });
        })
        | std::views::join
        | std::views::filter([](const auto& p) {
            const auto& [a, b] = p;
            return a.x != b.x && a.y != b.y;
        })
        | std::views::transform([](const auto& p) {
            const auto& [a, b] = p;
            return Rect(a, b);
        });

    auto intersectsWithPolygonFn = std::bind_back(&Rect::intersectsWithPolygon, polygonLines);
    auto isWithinPolygonFn = std::bind_back(&Rect::isWithinPolygon, polygonLines);
    auto areas = possibleRects
        | std::views::filter(std::not_fn(intersectsWithPolygonFn))
        | std::views::filter(isWithinPolygonFn)
        | std::views::transform(&Rect::area);

    auto result = std::ranges::max(areas);
    return std::to_string(result);
}

int main() {
    auto lines = getInput(DAY);
    std::println("Day {}", DAY);
    std::println("Part 1: {}", part1(lines));
    std::println("Part 2: {}", part2(std::move(lines)));
    
    return 0;
}
