#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    Arg,
    Id,
    Duplicate,
    NotFound,
    NoHistory,
    Unknown
};

std::string statusCode(Status status);

struct Lexed {
    std::string command;
    std::vector<std::string> fields;
};

bool readCommand(const std::string &raw, Lexed &out);
bool isIdentifier(const std::string &text);
bool parseInteger(const std::string &text, i64 &out);
bool boundedInteger(const std::string &text, i64 low, i64 high, i64 &out);
bool exactArity(const std::vector<std::string> &fields, std::size_t expected);

inline const std::vector<std::string> TIERS = {
    "EASY", "MODERATE", "HARD", "SEVERE", "LEGENDARY"
};

struct Quest {
    std::string qid;
    i64 base = 0;
    i64 enemy = 0;
    i64 skills = 0;
    i64 minutes = 0;
    i64 risk = 0;

    i64 score() const;
    std::string tier() const;
    std::string advice() const;
    Quest withDynamic(i64 nextEnemy, i64 nextSkills, i64 nextMinutes) const;
};

bool buildQuest(const std::string &qid, i64 base, i64 enemy, i64 skills,
                i64 minutes, i64 risk, Quest &out);

class Registry {
public:
    std::size_t count() const;
    const Quest *find(const std::string &qid) const;
    Quest *find(const std::string &qid);
    bool contains(const std::string &qid) const;
    void put(const Quest &quest);
    bool erase(const std::string &qid);
    std::vector<Quest> quests() const;
    std::vector<i64> tierCounts() const;

private:
    std::unordered_map<std::string, Quest> items_;
};

struct Entry {
    std::string kind;
    std::string qid;
    bool hasBefore = false;
    bool hasAfter = false;
    Quest before;
    Quest after;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 64);
    void record(const std::string &kind, const Quest *before, const Quest *after);
    std::size_t available() const;
    bool undoLast(Registry &registry);

private:
    std::vector<Entry> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;

    Status registerQuest(const std::vector<std::string> &fields, Quest &created);
    Status updateQuest(const std::vector<std::string> &fields, Quest &updated);
    Status removeQuest(const std::vector<std::string> &fields, Quest &removed);
    Status evaluateQuest(const std::vector<std::string> &fields, Quest &quest,
                         bool &alert);
    Status rollback(const std::vector<std::string> &fields, i64 &undone);
};

std::vector<Quest> byDifficulty(std::vector<Quest> quests);
std::vector<Quest> leaderboard(const Registry &registry, std::size_t limit);
std::vector<Quest> filterQuests(const Registry &registry,
                                bool (*predicate)(const Quest &));
std::vector<Quest> tierRoster(const Registry &registry, const std::string &tier);

struct Summary {
    i64 count = 0;
    i64 average = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 alerts = 0;
    i64 outliers = 0;
    std::vector<i64> tiers;
};

Summary summarize(const Registry &registry);
std::string formatReport(const Summary &summary);

}  // namespace engine
