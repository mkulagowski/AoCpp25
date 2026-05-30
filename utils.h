#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <format>
#include <print>
#include <filesystem>
#include <functional>
#include <ranges>
#include <optional>
#include <mdspan>

inline auto loadInput(int day) {
    auto filename = std::format("{:02}.txt", day);
    auto filepath = std::filesystem::path("inputs");
    filepath /= filename;
    std::ifstream input(filepath);
    if (!input.is_open()) {
        std::cerr << std::format("Error: Could not open {}", filepath.string()) << std::endl;
        return std::vector<std::string>{};
    }
    
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(input, line)) {
        lines.push_back(line);
    }
    
    return lines;
}

auto split_once(std::string_view str, char delimiter) -> std::pair<std::string_view, std::string_view> {
    auto pos = str.find(delimiter);
    if (pos == std::string_view::npos) {
        return {str, ""};
    }
    return {str.substr(0, pos), str.substr(pos + 1)};
}

auto trim(std::string_view str, char delimiter) -> std::string_view {
    auto res = str;
    auto beg = str.find_first_not_of(delimiter);
    if (beg != std::string_view::npos)
        res = res.substr(beg);

    auto end = str.find_last_not_of(delimiter);
    if (end != std::string_view::npos)
        res = res.substr(0, end + 1);
    
    return res;
}

const auto NEIGHBOURHOOD = std::to_array<std::pair<int32_t, int32_t>>({
    {-1, -1}, {0, -1}, {1, -1},
    {-1,  0},          {1,  0},
    {-1,  1}, {0,  1}, {1,  1}
});

template<typename T>
class Grid
{
public:
    Grid(size_t rows, size_t cols, std::vector<T>&& vals)
        : m_data(std::move(vals))
        , m_rows(rows)
        , m_cols(cols)
    {
    }

    Grid(size_t rows, size_t cols, const T& defaultValue)
        : m_data(rows * cols, defaultValue)
        , m_rows(rows)
        , m_cols(cols)
    {
    }
    
    auto get(size_t x, size_t y) const -> std::optional<T>
    {
        if (y >= m_rows || x >= m_cols)
            return std::nullopt;
        return m_data[y * m_cols + x];
    }

    auto set(size_t x, size_t y, T value) -> void
    {
        if (y < m_rows && x < m_cols)
            m_data[y * m_cols + x] = value;
    }

    auto rows() const -> size_t { return m_rows; }
    auto cols() const -> size_t { return m_cols; }
    auto asSpan() const { return std::mdspan(m_data.data(), m_rows, m_cols); }

    auto print(std::function<std::string(const T&)> printFunc) const -> void
    {
        for (size_t y = 0; y < m_rows; ++y) {
            for (size_t x = 0; x < m_cols; ++x) {
                std::cout << printFunc(m_data[y * m_cols + x]);
            }
            std::cout << std::endl;
        }
    }

    auto createCountGrid() const -> Grid<int>
    {
        auto counter = Grid<int>(m_rows, m_cols, 0);
        for (size_t y = 0; y < m_rows; ++y) {
            for (size_t x = 0; x < m_cols; ++x) {
                if (get(x, y).value_or(false)) {
                    for (const auto& [dx, dy] : NEIGHBOURHOOD) {
                        auto neighbourOpt = counter.get(x + dx, y + dy);
                        if (neighbourOpt.has_value()) {
                            counter.set(x + dx, y + dy, neighbourOpt.value() + 1);
                        }
                    }
                }
            }
        }
        return counter;
    }
private:
    std::vector<T> m_data;
    size_t m_rows;
    size_t m_cols;
};

template <typename T>
inline void hash_combine(std::size_t& seed, const T& v) {
    seed ^= std::hash<T>{}(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

namespace std {
    template <typename T>
    struct hash<std::vector<T>> {
        std::size_t operator()(const std::vector<T>& v) const {
            std::size_t seed = v.size();
            for (const auto& elem : v) {
                hash_combine(seed, elem);
            }
            return seed;
        }
    };

    template <typename T, typename U>
    struct hash<std::pair<T, U>> {
        std::size_t operator()(const std::pair<T, U>& x) const {
            std::size_t seed = 0;
            hash_combine(seed, x.first);
            hash_combine(seed, x.second);
            return seed;
        }
    };
}

template<typename ElemType>
class Matrix {
public:
    Matrix(size_t rows, size_t cols, ElemType defaultValue = ElemType{})
        : m_data(rows * cols, defaultValue)
        , m_rows(rows)
        , m_cols(cols)
    {
    }

    auto getView() {
        return std::mdspan(m_data.data(), m_rows, m_cols);
    }

    auto getTransposedView() {
        auto matrixView = getView();
        using MatrixType = decltype(matrixView);
        using Extents = typename MatrixType::extents_type;
        using Index = typename Extents::index_type;
        auto transposeMapping = std::layout_stride::mapping(
            Extents{matrixView.extent(1), matrixView.extent(0)},
            std::array<Index, MatrixType::rank()>{1, matrixView.extent(1)}
        );
        return std::mdspan(m_data.data(), transposeMapping);
    }

    // Assumes that the view is in row-major order and swaps rows idx1 and idx2.
    static auto swapRows(auto& matrixView, size_t idx1, size_t idx2) -> void {
        if (idx1 == idx2) return;

        auto columns = std::views::iota(size_t{0}, matrixView.extent(1));
        std::ranges::for_each(columns, [&](size_t col) { std::swap(matrixView[idx1, col], matrixView[idx2, col]); });
    }

    // Assumes that the view is in row-major order and performs row *= factor
    static auto multRow(auto& matrixView, size_t row, ElemType factor) -> void {
        if (factor == 1) return;

        auto columns = std::views::iota(size_t{0}, matrixView.extent(1));
        std::ranges::for_each(columns, [&](size_t col) { matrixView[row, col] *= factor; });
    }

    // Assumes that the view is in row-major order and performs row *= -1
    static auto negRow(auto& matrixView, size_t row) -> void {
        multRow(matrixView, row, -1);
    }

    // Assumes that the view is in row-major order and performs dstRow += srcRow * factor
    static auto addMultRows(auto& matrixView, size_t dstRow, size_t srcRow, ElemType factor) -> void {
        if (factor == 0) return;

        auto columns = std::views::iota(size_t{0}, matrixView.extent(1));
        std::ranges::for_each(columns, [&](size_t col) { matrixView[dstRow, col] += matrixView[srcRow, col] * factor; });
    }

    static auto print(auto& matrixView) -> void {
        for (size_t i = 0; i < matrixView.extent(0); ++i) {
            for (size_t j = 0; j < matrixView.extent(1); ++j) {
                std::print("{} ", matrixView[i, j]);
            }
            std::print("\n");
        }
    }

    private:
    std::vector<ElemType> m_data;
    const size_t m_rows;
    const size_t m_cols;

};