#ifndef QUEST_COMPANION_COMMON_HPP
#define QUEST_COMPANION_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
};

inline const std::string ACTIVE = "ACTIVE";
inline const std::string PAUSED = "PAUSED";
inline const std::string COMPLETE = "COMPLETE";

struct Quest {
    std::string id;
    std::string name;
    std::string category;
    i64 difficulty = 0;
    i64 objectives = 0;
    i64 done = 0;
    std::string status;
    std::vector<std::string> tags;
};

struct LexedLine {
    bool blank = true;
    std::string command;
    std::map<std::string, std::string> fields;
};

struct RollbackResult {
    Quest quest;
    i64 steps = 0;
};

struct QueryFilters {
    bool hasCategory = false;
    bool hasStatus = false;
    bool hasTag = false;
    std::string category;
    std::string status;
    std::string tag;
    i64 lowProgress = 0;
    i64 highProgress = 10000;
    i64 lowDifficulty = 1;
    i64 highDifficulty = 5;
    std::string sortKey = "id";
    std::string order = "asc";
    i64 limit = 100;
};

struct LeaderboardResult {
    std::vector<Quest> rows;
    std::string metric;
};

struct Stats {
    i64 count = 0;
    i64 active = 0;
    i64 paused = 0;
    i64 complete = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 topScore = 0;
};

bool validToken(const std::string& text, std::size_t limit, bool allowDot = false);
i64 decodeNonNegative(const std::string& raw);
std::vector<std::string> splitTags(const std::string& raw);
LexedLine lexLine(const std::string& line);
bool hasField(const std::map<std::string, std::string>& fields, const std::string& key);

i64 progressOf(const Quest& quest);
i64 scoreOf(const Quest& quest);
std::string tagText(const std::vector<std::string>& tags);
std::string canonicalStatus(i64 done, i64 objectives, const std::string* requested);
void validateQuest(const Quest& quest);

class Registry {
public:
    void insert(const Quest& quest);
    bool has(const std::string& questId) const;
    Quest* find(const std::string& questId);
    const Quest* find(const std::string& questId) const;
    void replace(const Quest& quest);
    std::vector<Quest> allQuests() const;
    std::size_t size() const;
    Stats statusCounts() const;
private:
    std::unordered_map<std::string, Quest> items_;
    std::vector<std::string> order_;
};

class JournalLog {
public:
    void record(const Quest& quest);
    std::size_t historySize(const std::string& questId) const;
    Quest rollback(const std::string& questId, i64 steps);
    std::vector<std::string> checkpointIds() const;
private:
    std::map<std::string, std::vector<Quest>> histories_;
};

void requireOnly(const std::map<std::string, std::string>& fields,
                 const std::vector<std::string>& allowed);
void requireFields(const std::map<std::string, std::string>& fields,
                   const std::vector<std::string>& names);

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Quest registerQuest(const std::map<std::string, std::string>& fields);
    Quest update(const std::map<std::string, std::string>& fields);
    RollbackResult rollback(const std::map<std::string, std::string>& fields);
private:
    Registry& registry_;
    JournalLog& journal_;
};

QueryFilters parseFilters(const std::map<std::string, std::string>& fields);
std::vector<Quest> filterQuests(const std::vector<Quest>& quests,
                                const std::map<std::string, std::string>& fields);
LeaderboardResult leaderboard(const std::vector<Quest>& quests,
                              const std::map<std::string, std::string>& fields);
i64 metricValue(const Quest& quest, const std::string& metric);
bool idLess(const Quest& left, const Quest& right);

Stats computeStats(const std::vector<Quest>& quests);
std::string renderStats(const Stats& stats);
std::string renderQuest(const Quest& quest, std::size_t history);
std::string renderRegister(const Quest& quest, std::size_t history);
std::string renderUpdate(const Quest& quest, std::size_t history);
std::string renderRollback(const Quest& quest, i64 steps, std::size_t history);
std::string renderMatch(const Quest& quest);
std::string renderRank(std::size_t rank, const Quest& quest, const std::string& metric);

} // namespace engine

#endif
