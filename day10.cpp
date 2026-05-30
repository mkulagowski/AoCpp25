#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <print>
#include <format>
#include <bitset>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <climits>
#include <algorithm>

constexpr int DAY = 10;

using Buttons = std::vector<int>;

class Manual {
public:
    Manual(std::bitset<16> lights,
           std::vector<Buttons>&& buttonToLights,
           std::vector<int>&& joltageRatings,
            size_t size)
        : lights(lights)
        , buttonToLights(std::move(buttonToLights))
        , joltageRatings(std::move(joltageRatings))
        , size(size)
    {
    }

    static auto fromString(const std::string& str) -> Manual {
        auto parts = str
            | std::views::split(' ')
            | std::views::transform([](const auto& c) { return std::ranges::to<std::string>(c); })
            | std::ranges::to<std::vector>();
        std::bitset<16> lights;
        size_t size = parts.front().size() - 2;
        for (int i = 1; i < parts.front().size() - 1; ++i) {
            const bool isSet = parts.front()[i] == '#';
            lights.set(i - 1, isSet);
        }
        auto joltageRatings = parts.back()
            | std::views::drop(1)
            | std::views::take(parts.back().size() - 2)
            | std::views::split(',')
            | std::views::transform([](const auto& r) { return std::ranges::to<std::string>(r); })
            | std::views::transform([](const auto& str) { return std::stoi(str); })
            | std::ranges::to<std::vector>();

        std::vector<Buttons> buttonToLights;
        buttonToLights.reserve(parts.size() - 2);
        for (int i = 1; i < parts.size() - 1; ++i) {
            auto button = parts[i]
                | std::views::drop(1)
                | std::views::take(parts[i].size() - 2)
                | std::views::split(',')
                | std::views::transform([](const auto& r) { return std::ranges::to<std::string>(r); })
                | std::views::transform([](const auto& str) { return std::stoi(str); })
                | std::ranges::to<std::vector>();
            buttonToLights.push_back(std::move(button));
        }

        return Manual(lights, std::move(buttonToLights), std::move(joltageRatings), size);
    }
    std::bitset<16> lights;
    std::vector<Buttons> buttonToLights;
    std::vector<int> joltageRatings;
    size_t size;
};

using InputType = std::vector<Manual>;

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);
    return data | std::views::transform(Manual::fromString) | std::ranges::to<std::vector>();
}

bool DEBUG = false;

auto crackLights(const Manual& manual) -> int {
    auto lights = decltype(manual.lights){};
    std::unordered_map<std::bitset<16>, int> stateToSteps;
    stateToSteps[manual.lights] = 0;
    std::unordered_set<std::bitset<16>> statesToProcess = {lights};
    while (!statesToProcess.empty()) {
        auto newStatesToProcess = std::unordered_set<std::bitset<16>>{};
        for (const auto& state : statesToProcess) {
            int steps = stateToSteps[state];
            for (const auto& buttonLights : manual.buttonToLights) {
                if (DEBUG) {
                    std::print("At step {}, pressing button that toggles lights: ", steps);
                    for (const auto& lightIdx : buttonLights) {
                        std::print("{} ", lightIdx);
                    }
                    std::println(" on state {}", state.to_string());
                }
                auto newState = state;
                for (const auto& lightIdx : buttonLights) {
                    newState.flip(lightIdx);
                }

                if (newState == manual.lights) {
                    return steps + 1;
                }

                if (!stateToSteps.contains(newState) || stateToSteps[newState] > steps + 1) {
                    stateToSteps[newState] = steps + 1;
                    newStatesToProcess.insert(newState);
                }
            }
        }
        statesToProcess = std::move(newStatesToProcess);
    }

    return 0;
}

auto part1(const InputType& data) -> std::string {
    auto result = std::ranges::fold_left(data | std::views::transform(crackLights), 0, std::plus{});
    return std::to_string(result);
}

constexpr auto lcmWithSign(auto x, auto y)
{
    // Not using std::lcm to retain the sign
    return x * y / std::gcd(x, y);
}

void swapColumns(std::vector<std::vector<int>>& A, int a, int b) {
    if (a == b) return;
    for (auto& row : A)
        std::swap(row[a], row[b]);
}

int modifiedGaussianElimination(std::vector<std::vector<int>>& A) {
    const int rows = static_cast<int>(A.size());
    const int cols = static_cast<int>(A.front().size());
    int pivots = 0;
    int end = cols - 2; // last swappable column index (before RHS)

    // Forward elimination (Row Echelon Form)
    for (int row = 0, pivotCol = 0; row < rows && pivotCol <= end; ++row) {
        auto& pivotRow = A[row];
        bool pivotExists = pivotRow[pivotCol] != 0;

        // Find a pivot by searching rows below, or swap column to end
        // todo: this while can be extracted to a findPivot function
        while (!pivotExists && pivotCol <= end) {
            for (int r = row; !pivotExists && r < rows; ++r) {
                if (A[r][pivotCol] != 0) {
                    std::swap(pivotRow, A[r]);
                    pivotExists = true;
                }
            }
            if (!pivotExists) {
                swapColumns(A, pivotCol, end--);
            }
        }

        if (pivotExists) {
            ++pivots;
            // Make pivot positive
            if (pivotRow[pivotCol] < 0) {
                for (int col = pivotCol; col < cols; ++col)
                    pivotRow[col] *= -1;
            }
            // Eliminate rows below
            for (int r = row + 1; r < rows; ++r) {
                if (A[r][pivotCol] != 0) {
                    int lcm = lcmWithSign(pivotRow[pivotCol], A[r][pivotCol]);
                    int pivotFactor = lcm / pivotRow[pivotCol];
                    int rowFactor = lcm / A[r][pivotCol];
                    for (int col = pivotCol; col < cols; ++col) {
                        A[r][col] = A[r][col] * rowFactor - pivotRow[col] * pivotFactor;
                    }
                }
            }
            ++pivotCol;
        }
    }

    // Backward elimination (Reduced Row Echelon Form)
    for (int pivot = pivots - 1; pivot > 0; --pivot) {
        const auto& pivotRow = A[pivot];
        for (int r = pivot - 1; r >= 0; --r) {
            if (A[r][pivot] != 0) {
                int lcm = lcmWithSign(pivotRow[pivot], A[r][pivot]);
                int pivotFactor = lcm / pivotRow[pivot];
                int candidateFactor = lcm / A[r][pivot];
                for (int col = r; col < cols; ++col) {
                    A[r][col] = A[r][col] * candidateFactor - pivotRow[col] * pivotFactor;
                }
            }
        }
    }

    return pivots;
}

int uniqueBackSubstitution(int n, const std::vector<std::vector<int>>& A, int pivots) {
    int total = 0;
    for (int pivot = pivots - 1; pivot >= 0; --pivot) {
        int res = A[pivot][n - 1] / A[pivot][pivot];
        total += res;
    }
    return total;
}

int ceilDiv(int a, int b) {
    return a % b == 0 ? a / b : a / b + 1;
}

std::pair<int, int> getInitBounds(int n, const std::vector<std::vector<int>>& A,
                                   int pivots, int xVar, int maxPower) {
    int left = 0, right = maxPower;
    for (int r = pivots - 1; r >= 0; --r) {
        if (A[r][xVar] != 0) {
            // Check if this row has only this one free variable
            bool isUnique = true;
            for (int c = pivots; c < n - 1 && isUnique; ++c) {
                if (c != xVar && A[r][c] != 0)
                    isUnique = false;
            }
            if (isUnique) {
                int factor = A[r][xVar];
                if (factor > 0) {
                    int bound = A[r][n - 1] / factor;
                    if (bound < right) right = bound;
                } else {
                    int bound = ceilDiv(A[r][n - 1], factor);
                    if (bound > left) left = bound;
                }
            }
        }
    }
    return {left, right};
}

std::pair<int, int> getUpdatedBounds(int n, const std::vector<std::vector<int>>& A,
                                      int pivots, const std::vector<int>& X,
                                      const std::vector<std::pair<int, std::pair<int, int>>>& freeVars,
                                      int freeVarPtr) {
    auto &[xVar, bounds] = freeVars[freeVarPtr];
    auto [left, right] = bounds;

    for (int r = pivots - 1; r >= 0; --r) {
        if (A[r][xVar] != 0) {
            int factor = A[r][xVar];
            int res = A[r][n - 1];
            bool canCalc = true;
            for (int c = pivots; c < n - 1 && canCalc; ++c) {
                if (c != xVar && A[r][c] != 0) {
                    if (X[c] >= 0) {
                        res -= X[c] * A[r][c];
                    } else {
                        canCalc = false;
                    }
                }
            }
            if (canCalc) {
                if (factor > 0) {
                    int bound = res / factor;
                    if (bound < right) right = bound;
                } else {
                    int bound = ceilDiv(res, factor);
                    if (bound > left) left = bound;
                }
            }
        }
    }
    return {left, right};
}

int dfs(int n, const std::vector<std::vector<int>>& A, int pivots,
        std::vector<int>& X,
        const std::vector<std::pair<int, std::pair<int, int>>>& freeVars,
        int freeVarPtr, int base) {
    int best = std::numeric_limits<int>::max();
    int xVar = freeVars[freeVarPtr].first;

    auto [left, right] = freeVarPtr > 0
        ? getUpdatedBounds(n, A, pivots, X, freeVars, freeVarPtr)
        : freeVars[freeVarPtr].second;

    if (freeVarPtr == static_cast<int>(freeVars.size()) - 1) {
        // Innermost free variable: do full back-substitution check
        for (int val = left; val <= right; ++val) {
            X[xVar] = val;
            int total = base + val;
            bool valid = true;
            for (int r = pivots - 1; r >= 0 && valid; --r) {
                int factor = A[r][r];
                int res = A[r][n - 1];
                for (int c = r + 1; c < n - 1; ++c) {
                    res -= A[r][c] * X[c];
                }
                int finalRes = res / factor;
                if (res != finalRes * factor || finalRes < 0) {
                    valid = false;
                } else {
                    X[r] = finalRes;
                    total += finalRes;
                }
            }
            if (valid && total < best)
                best = total;
        }
        X[xVar] = -1;
        return best;
    }

    // Recurse for outer free variables
    for (int val = left; val <= right; ++val) {
        X[xVar] = val;
        int res = dfs(n, A, pivots, X, freeVars, freeVarPtr + 1, base + val);
        if (res < best) best = res;
        X[xVar] = -1;
    }
    return best;
}

int multiBackSubstitution(int n, const std::vector<std::vector<int>>& A,
                           int pivots, int maxPower) {
    // Compute initial bounds for each free variable
    std::vector<std::pair<int, std::pair<int, int>>> freeVars;
    for (int xVar = pivots; xVar < n - 1; ++xVar) {
        freeVars.push_back({xVar, getInitBounds(n, A, pivots, xVar, maxPower)});
    }
    // Sort by shortest bound range first for better pruning
    std::ranges::sort(freeVars, {}, [](const auto& x) { return x.second.second - x.second.first; });

    std::vector<int> X(n - 1, -1);
    return dfs(n, A, pivots, X, freeVars, 0, 0);
}

auto crackJoltagesV2(const Manual& manual) -> uint64_t {
    const int numButtons = static_cast<int>(manual.buttonToLights.size());
    const int numJolts = static_cast<int>(manual.joltageRatings.size());
    const int n = numButtons + 1; // columns = buttons + RHS

    // Build augmented matrix: rows = joltages, columns = buttons + RHS
    std::vector<std::vector<int>> A(numJolts, std::vector<int>(n, 0));
    for (int c = 0; c < numButtons; ++c) {
        for (int r : manual.buttonToLights[c]) {
            A[r][c] = 1;
        }
    }
    int maxPower = 0;
    for (int r = 0; r < numJolts; ++r) {
        A[r][n - 1] = manual.joltageRatings[r];
        maxPower = std::max(maxPower, manual.joltageRatings[r]);
    }

    int pivots = modifiedGaussianElimination(A);

    if (pivots == n - 1) {
        return static_cast<uint64_t>(uniqueBackSubstitution(n, A, pivots));
    }
    return static_cast<uint64_t>(multiBackSubstitution(n, A, pivots, maxPower));
}

// After multiple days of trying, it seems that system of linear equations approach
// is the only way to solve part 2 in a reasonable time.
// Not my cup of team, so this time I grabbed solution from Solution Mega-thread. sad :<
auto part2(InputType&& data) -> std::string {
    uint64_t result = 0;
    for (const auto& manual : data) {
        result += crackJoltagesV2(manual);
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
