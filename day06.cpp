#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <format>
#include <deque>

constexpr int DAY = 6;

enum class CommandType {
    ADD,
    MULTIPLY
};

using InputType = std::pair<std::vector<std::vector<std::string>>, std::vector<CommandType>>;


auto commandFromChar(char cmdChar) -> std::optional<CommandType> {
    switch(cmdChar) {
        case '+': return CommandType::ADD;
        case '*': return CommandType::MULTIPLY;
        default: return std::nullopt;
    }
}

inline auto getInput(int day) -> InputType {
    auto data = loadInput(day);

    auto columnNumbers = std::vector<std::vector<std::string>>{};
    auto columnCommands = std::vector<CommandType>{};
    auto rows = data.size();
    auto cols = data.front().size();
    bool newColumnFound = true;
    auto digits = std::vector<std::string>{};
    char cmd;
    for (int x = 0; x < cols; x++) {
        if (newColumnFound) {
            newColumnFound = false;
            digits = std::vector<std::string>(rows - 1); // when we start new column, reset digits for the curr col
            cmd = data.back()[x]; // when we start new column, first char from last row is command
        }

        bool emptyCol = true;
        // we iterate the rows in the column
        // last subcolumn is a column full of spaces - will need to remove them later
        for (int y = 0; y < rows - 1; y++) {
            const auto& ch = data[y][x];
            if (ch != ' ')
                emptyCol = false;
            digits[y].push_back(ch);
        }

        if (emptyCol || x == cols - 1) {
            // if column was empty or its the last one, then save the data and mark that next column is new
            newColumnFound = true;
            if (emptyCol) {
                for (auto& d : digits)
                    d.pop_back();
            }
            columnNumbers.push_back(std::move(digits));
            columnCommands.push_back(commandFromChar(cmd).value());
        }
    }

    return std::make_pair(std::move(columnNumbers), std::move(columnCommands));
}

auto evaluate(CommandType command, uint64_t a, uint64_t b) -> uint64_t {
    if (command == CommandType::ADD) {
        return std::invoke(std::plus<uint64_t>{}, a, b);
    } else {
        return std::invoke(std::multiplies<uint64_t>{}, a, b);
    }
}

auto part1(const InputType& data) -> std::string {
    uint64_t result = 0;
    
    const auto& [numbersList, commands] = data;
    for (int i = 0; i < commands.size(); i++) {
        const auto command = commands[i];
        uint64_t commandResult = command == CommandType::ADD ? 0 : 1;
        for (const auto& num : numbersList[i]) {
            commandResult = std::invoke(evaluate, command, commandResult, std::stoull(num));
        }
        result += commandResult;
    }
    
    return std::to_string(result);
}

auto part2(InputType&& data) -> std::string {
    uint64_t result = 0;

    const auto& [columnNumbers, columnCommands] = data;
    for (int i = 0; i < columnCommands.size(); i++) {
        const auto command = columnCommands[i];
        const auto& numbers = columnNumbers[i];
        const auto colSize = numbers.front().size();
        auto cephalophodNums = std::vector<std::string>(colSize);
        for (int j = 0; j < colSize; j++) {
            for (const auto& num : numbers) {
                if (num[j] != ' ')
                    cephalophodNums[j].push_back(num[j]);
            }
        }
            
        uint64_t commandResult = command == CommandType::ADD ? 0 : 1;
        for (const auto& num : cephalophodNums)
            commandResult = std::invoke(evaluate, command, commandResult, std::stoull(num));
        result += commandResult;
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
