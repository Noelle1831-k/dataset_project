#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Duplicate,
    Overflow,
    Range,
    BadRange,
    UnknownCmd,
    Empty
};

struct Player {
    std::string pid;
    std::string name;
    std::string sport;
    std::string role;
    i64 goals = 0;
    i64 assists = 0;
    i64 saves = 0;
};

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> args;
};

bool lexHas(const ParsedLine& parsed, const std::string& key);
Status lexParse(const std::string& line, ParsedLine* parsed);
Status lexUint(const std::string& raw, i64 limit, i64* value);
Status lexValidateId(const std::string& raw, std::string* value);
Status lexValidateName(const std::string& raw, std::string* value);
Status lexValidateSport(const std::string& raw, std::string* value);
Status lexValidateRole(const std::string& raw, std::string* value);
Status lexCheckKeys(const ParsedLine& parsed,
                    std::initializer_list<const char*> allowed);

bool domainValidSport(const std::string& value);
bool domainValidRole(const std::string& value);
i64 domainScore(const Player& player);
Player domainMakePlayer(const std::string& pid, const std::string& name,
                        const std::string& sport, const std::string& role);
i64 domainMetric(const Player& player, const std::string& metric);

struct Snapshot {
    std::vector<Player> players;
};

class Registry {
public:
    bool add(const Player& player);
    Player* get(const std::string& pid);
    bool remove(const std::string& pid);
    std::vector<Player*> allPlayers();
    int count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);

private:
    std::unordered_map<std::string, Player> players_;
};

struct JournalEntry {
    int seq = 0;
    std::string command;
    Snapshot snapshot;
};

class JournalLog {
public:
    int record(const std::string& command, const Registry& registry);
    int size() const;
    bool rollback(int steps, Registry& registry, int* seq, int* players);

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Status registerPlayer(const ParsedLine& parsed, std::vector<std::string>* lines);
    Status updatePlayer(const ParsedLine& parsed, std::vector<std::string>* lines);
    Status recordStats(const ParsedLine& parsed, std::vector<std::string>* lines);
    Status removePlayer(const ParsedLine& parsed, std::vector<std::string>* lines);
    Status rollback(const ParsedLine& parsed, std::vector<std::string>* lines);

private:
    Registry& registry_;
    JournalLog& journal_;
};

struct FilterResult {
    std::vector<Player*> shown;
    std::vector<Player*> matched;
};

struct LeaderResult {
    std::vector<Player*> shown;
    std::vector<Player*> pool;
    std::string metric;
};

Status searchFilter(const std::vector<Player*>& players, const ParsedLine& parsed,
                    FilterResult* result);
Status searchLeaderboard(const std::vector<Player*>& players,
                         const ParsedLine& parsed, LeaderResult* result);

struct Summary {
    i64 count = 0;
    i64 goals = 0;
    i64 assists = 0;
    i64 saves = 0;
    i64 meanScore = 0;
    i64 medianScore = 0;
    i64 p90Score = 0;
    i64 outliers = 0;
};

i64 metricsMean(const std::vector<i64>& scores);
i64 metricsMedian(const std::vector<i64>& scores);
i64 metricsP90(const std::vector<i64>& scores);
Summary metricsSummarize(const std::vector<Player*>& players);
std::string metricsFormatPlayer(const Player& player);
std::string metricsFormatRank(int index, const Player& player,
                              const std::string& metric);
std::string metricsFormatSummary(const Summary& summary);

}  // namespace engine

#endif
