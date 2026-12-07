#ifndef P278_COMMON_HPP
#define P278_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MARGIN_SCALE = 10000;
constexpr i64 MAX_ID_LEN = 32;
constexpr i64 MAX_AMOUNT = 100000000;
constexpr std::size_t MAX_ENTITIES = 2048;
constexpr i64 STRONG_BPS = 3000;
constexpr i64 SOLID_BPS = 2000;
constexpr i64 FAIR_BPS = 1000;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Syntax,
    Type,
    Bounds,
    Duplicate,
    Capacity,
    Rollback,
    Unknown
};

std::string statusText(Status status);
Status fail(Status status, std::string &error);

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> params;
};

Status lexParseLine(const std::string &line, ParsedLine &parsed, std::string &error);
Status lexEnsureKeys(const std::map<std::string, std::string> &params,
                     std::initializer_list<const char *> allowed, std::string &error);
Status lexReadInt(const std::map<std::string, std::string> &params,
                  const std::string &key, i64 fallback, bool required,
                  i64 minimum, i64 maximum, i64 &out, std::string &error);
Status lexReadChoice(const std::map<std::string, std::string> &params,
                     const std::string &key, std::initializer_list<const char *> allowed,
                     const std::string &fallback, std::string &out, std::string &error);

struct Entity {
    std::string id;
    i64 revenue = 0;
    i64 cost = 0;

    i64 profit() const;
    i64 bps() const;
    std::string grade() const;
    std::string alert() const;
};

i64 truncDiv(i64 numerator, i64 denominator);
i64 marginBps(i64 revenue, i64 cost);
std::string formatPct(i64 bps);
bool validId(const std::string &value);
Entity buildEntity(const std::string &id, i64 revenue, i64 cost);

struct Outcome {
    std::vector<std::string> lines;
    bool stop = false;
};

class Registry {
public:
    std::size_t count() const;
    const Entity *find(const std::string &id) const;
    bool contains(const std::string &id) const;
    bool add(const Entity &entity);
    bool replace(const Entity &entity);
    bool remove(const std::string &id);
    const std::vector<Entity> &all() const;
    void totals(i64 &revenue, i64 &cost) const;
    std::size_t lossCount() const;

private:
    std::vector<Entity> items_;
};

struct JournalEntry {
    enum class Kind { Register, Update, Remove };
    Kind kind;
    Entity oldEntity;
    Entity nextEntity;
    bool hasOld = false;
    bool hasNext = false;
};

class JournalLog {
public:
    std::size_t size() const;
    void recordRegister(const Entity &entity);
    void recordUpdate(const Entity &oldEntity, const Entity &nextEntity);
    void recordRemove(const Entity &entity);
    Status rollback(Registry &registry, i64 steps, std::string &error);

private:
    std::vector<JournalEntry> entries_;
};

Outcome opsRegister(Registry &registry, JournalLog &journal,
                    const std::map<std::string, std::string> &params);
Outcome opsUpdate(Registry &registry, JournalLog &journal,
                  const std::map<std::string, std::string> &params);
Outcome opsRemove(Registry &registry, JournalLog &journal,
                  const std::map<std::string, std::string> &params);
Outcome opsRollback(Registry &registry, JournalLog &journal,
                    const std::map<std::string, std::string> &params);

Outcome srchFilter(const Registry &registry,
                   const std::map<std::string, std::string> &params);
Outcome srchLeaderboard(const Registry &registry,
                        const std::map<std::string, std::string> &params);

class MetricsCalculator {
public:
    i64 meanBps(const std::vector<i64> &values) const;
    i64 medianBps(const std::vector<i64> &values) const;
    i64 percentileBps(const std::vector<i64> &values, int percentile) const;
    std::string rollup(const std::vector<Entity> &entities) const;
    std::string single(const Entity &entity) const;
};

Outcome metReport(const Registry &registry, const MetricsCalculator &calculator,
                  const std::map<std::string, std::string> &params);

} // namespace engine

#endif
