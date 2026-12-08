#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Range, Syntax };

struct DomainError : std::runtime_error {
    std::string code;
    DomainError(std::string c, const std::string &message)
        : std::runtime_error(message), code(std::move(c)) {}
};

bool lexIsUpperWord(const std::string &text);
Status lexDecode(const std::string &line, std::string &command, Fields &fields);
i64 lexInteger(const std::string &raw);

bool domValidId(const std::string &id);
i64 domRequireInt(const std::string &name, const std::string &raw);

struct Quest {
    std::string id;
    i64 tier = 0;
    i64 enemy = 0;
    i64 skills = 0;
    i64 time = 0;
    i64 score() const;
    std::string band() const;
    std::string alert() const;
    std::string line() const;
};

Quest domBuild(const Fields &raw);
Quest domChanged(const Quest &base, const Fields &changes);

class Registry {
public:
    i64 count() const;
    Quest &get(const std::string &id);
    const Quest &get(const std::string &id) const;
    Quest *find(const std::string &id);
    const Quest *find(const std::string &id) const;
    void add(const Quest &quest);
    void replace(const Quest &quest);
    Quest remove(const std::string &id);
    std::vector<Quest> all() const;
    void restore(const Quest &quest);
    void clear();
private:
    std::map<std::string, Quest> quests_;
    i64 registered_ = 0;
    i64 removed_ = 0;
};

struct Transaction {
    std::string kind;
    bool hasBefore = false;
    bool hasAfter = false;
    Quest before;
    Quest after;
};

class JournalLog {
public:
    void record(const std::string &kind, const Quest *before, const Quest *after);
    i64 rollback(Registry &registry, i64 count);
    i64 size() const;
    void clear();
private:
    std::deque<Transaction> transactions_;
};

std::vector<Quest> srchFilter(const std::vector<Quest> &quests, const Fields &fields);
std::vector<Quest> srchLeaderboard(const std::vector<Quest> &quests, i64 k);

struct Summary {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
};

Summary metSummary(const std::vector<Quest> &quests);
std::vector<std::string> metRenderQuests(const std::vector<Quest> &quests, const std::string &label);
std::vector<std::string> metRenderLeaderboard(const std::vector<Quest> &rows);
std::map<std::string, i64> metBandTable(const std::vector<Quest> &quests);

class OperationEngine {
public:
    std::vector<std::string> execute(const std::string &command, const Fields &fields);
private:
    std::vector<std::string> doRegister(const Fields &fields);
    std::vector<std::string> doUpdate(const Fields &fields);
    std::vector<std::string> doRemove(const Fields &fields);
    std::vector<std::string> doFilter(const Fields &fields);
    std::vector<std::string> doLeaderboard(const Fields &fields);
    std::vector<std::string> doRollback(const Fields &fields);
    void only(const Fields &fields, const std::vector<std::string> &allowed,
              const std::vector<std::string> &required) const;
    Registry registry_;
    JournalLog journal_;
};
} // namespace engine
