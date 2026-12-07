#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(std::string code) : code_(std::move(code)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    std::string code() const { return code_; }
private:
    std::string code_;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Player {
    std::string name;
    std::string theme;
    std::string difficulty;
    i64 bestScore = 0;
    i64 lastScore = 0;
    i64 games = 0;
    i64 completedGames = 0;
    i64 totalMoves = 0;
    i64 totalMatches = 0;
    i64 totalTimeMs = 0;
};

struct Registry {
    std::unordered_map<std::string, Player> players;
    bool add(const Player &player);
    Player *find(const std::string &name);
    const Player *find(const std::string &name) const;
    bool remove(const std::string &name);
    std::size_t count() const;
    std::vector<Player> all() const;
    std::unordered_map<std::string, Player> copyState() const;
    void restore(const std::unordered_map<std::string, Player> &snapshot);
};

struct JournalEntry {
    std::string operation;
    std::unordered_map<std::string, Player> snapshot;
};

struct Journal {
    std::vector<JournalEntry> entries;
    void record(const Registry &repository, const std::string &operation);
    std::size_t size() const;
    i64 rollback(Registry &repository, i64 steps);
    std::string handle(const std::map<std::string, std::string> &fields,
                       Registry &repository);
};

struct Stats {
    i64 count = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

bool tokenizeLine(const std::string &line, ParsedLine &out);
i64 parseUint(const std::string &text);
std::string requireField(const std::map<std::string, std::string> &fields,
                         const std::string &key);
void allowOnly(const std::map<std::string, std::string> &fields,
               const std::vector<std::string> &names);
std::string trim(const std::string &text);
std::string upperCopy(std::string text);
std::string lowerCopy(std::string text);

std::string validateName(const std::string &raw);
std::string validateTheme(const std::string &raw);
std::string validateDifficulty(const std::string &raw);
Player makePlayer(const std::string &name, const std::string &theme,
                  const std::string &difficulty);
i64 targetPairs(const std::string &difficulty);
i64 difficultyMultiplier(const std::string &difficulty);
i64 scoreGame(i64 moves, i64 matches, i64 timeMs,
              const std::string &difficulty);
void validateGame(const Player &player, i64 moves, i64 matches, i64 timeMs);

struct OperationEngine {
    Registry *repository;
    Journal *journal;
    OperationEngine(Registry &registry, Journal &log);
    std::string registerPlayer(const std::map<std::string, std::string> &fields);
    std::string update(const std::map<std::string, std::string> &fields);
    std::string remove(const std::map<std::string, std::string> &fields);
    std::string play(const std::map<std::string, std::string> &fields);
};

bool matchesFilters(const Player &player, const std::string &theme,
                    const std::string &difficulty, i64 minScore);
std::vector<Player> sortForFilter(std::vector<Player> players);
std::vector<Player> rankForBoard(std::vector<Player> players, i64 minGames);

struct SearchService {
    Registry *repository;
    explicit SearchService(Registry &registry);
    std::string handleFilter(const std::map<std::string, std::string> &fields);
    std::string handleLeaderboard(
        const std::map<std::string, std::string> &fields);
};

Stats computeStats(const std::vector<Player> &players);
std::string renderFilter(const std::vector<Player> &players);
std::string renderLeaderboard(const std::vector<Player> &players);

} // namespace engine
