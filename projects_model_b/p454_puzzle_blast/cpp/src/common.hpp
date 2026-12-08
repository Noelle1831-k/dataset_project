#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct ProtocolError : public std::exception {
    std::string code;
    explicit ProtocolError(std::string value) : code(std::move(value)) {}
    const char *what() const noexcept override { return code.c_str(); }
};

struct GameState {
    int width = 0;
    int height = 0;
    int colors = 0;
    i64 seed = 0;
    i64 rng = 0;
    std::vector<std::vector<int>> board;
    i64 score = 0;
    int moves = 0;
    i64 total_cleared = 0;
    int max_cascade = 0;
    std::vector<i64> gains;
    std::unordered_map<int, i64> cleared;
};

struct QueryArgs {
    std::string mode;
    i64 first = 0;
    i64 second = 0;
};

struct SwapOutcome {
    bool ok = false;
    std::string code;
    i64 cleared = 0;
    int cascades = 0;
    i64 gain = 0;
};

struct CommandResult {
    bool stop = false;
    std::vector<std::string> lines;
};

std::vector<std::string> tokenize(const std::string &line);
i64 decodeInt(const std::string &text);
i64 requireRange(i64 value, i64 low, i64 high);
std::vector<i64> parseExact(const std::vector<std::string> &tokens,
                            std::size_t count, i64 low, i64 high);
QueryArgs parseQueryArgs(const std::vector<std::string> &tokens);

i64 nextRand(i64 rng);
i64 levelFor(i64 score);
GameState cloneState(const GameState &state);
std::set<std::pair<int, int>> findMatches(const GameState &state);
bool validColor(int value, int colors);

class Registry {
public:
    explicit Registry(const GameState &state);
    int cell(int x, int y) const;
    i64 countColor(int color) const;
    i64 cells() const;
    i64 basisPoints(i64 count) const;
    i64 clearedCount(int color) const;
    const GameState &state() const;
private:
    const GameState &state_;
};

GameState initialState(int width, int height, int colors, i64 seed);
void refill(GameState &state);
i64 resolve(GameState &state, int &cascades, i64 &gain);
SwapOutcome attemptSwap(GameState &state, const std::vector<i64> &coords,
                        class JournalLog &journal);
bool undo(GameState &state, class JournalLog &journal, GameState &restored);

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 256);
    void push(const GameState &snapshot);
    bool pop(GameState &restored);
    std::size_t depth() const;
    void clear();
private:
    std::size_t limit_;
    std::deque<GameState> entries_;
};

std::string filterColor(const GameState &state, int color);
std::string lookupCell(const GameState &state, i64 x, i64 y);
std::vector<std::string> rankColors(const GameState &state, int limit);

i64 integerMean(const std::vector<i64> &values);
i64 integerMedian(const std::vector<i64> &values);
std::pair<int, i64> leadingColor(const GameState &state);
std::string buildReport(const GameState &state);

}  // namespace engine
