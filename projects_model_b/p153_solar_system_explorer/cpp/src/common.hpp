#ifndef SOLAR_COMMON_HPP
#define SOLAR_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Constraint, Range, Duplicate, Syntax };

inline const char *errorCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ERR ARG";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Exists: return "ERR EXISTS";
        case Status::Constraint: return "ERR CONSTRAINT";
        case Status::Range: return "ERR RANGE";
        case Status::Duplicate: return "ERR DUPLICATE";
        case Status::Syntax: return "ERR SYNTAX";
        default: return "";
    }
}

constexpr std::size_t kMaxArgs = 16;
constexpr std::size_t kMaxLine = 512;
constexpr i64 kMaxOrbit = 10000000000LL;
constexpr i64 kMaxRadius = 10000000LL;
constexpr i64 kMaxPeriod = 1000000LL;
constexpr int kJournalLimit = 1024;

struct Entity {
    std::string ident;
    std::string name;
    std::string kind;
    std::string parent;
    i64 orbitKm = 0;
    i64 radiusKm = 0;
    i64 periodDays = 0;
    int seq = 0;
};

class Registry {
    std::unordered_map<std::string, Entity> index_;
    int nextSeq_ = 1;
public:
    Entity *find(const std::string &ident);
    const Entity *find(const std::string &ident) const;
    bool contains(const std::string &ident) const;
    void add(const Entity &source);
    bool replace(const Entity &entity);
    bool remove(const std::string &ident);
    std::size_t count() const;
    std::vector<Entity> entities() const;
    int childCount(const std::string &ident) const;
    bool isDescendant(const std::string &candidate, const std::string &ancestor) const;
};

struct UndoEntry {
    std::string action;
    Entity before;
    Entity after;
};

class Journal {
    std::deque<UndoEntry> entries_;
public:
    void recordAdd(const Entity &entity);
    void recordUpdate(const Entity &before, const Entity &after);
    void recordRemove(const Entity &entity);
    std::size_t size() const;
    int rollback(Registry &registry, int steps);
};

Status parseLine(const std::string &raw, std::string &command, Args &args);
Status parseInteger(const std::string &text, i64 low, i64 high, i64 &out);
Status requireArg(const Args &args, const std::string &key, std::string &out);
Status rejectUnknown(const Args &args, std::initializer_list<std::string_view> allowed);

bool kindValid(const std::string &kind);
Status makeEntity(const Args &args, int seq, Entity &out);
Status checkInvariants(const Entity &entity);
Status applyField(Entity &entity, const std::string &field, const std::string &value);
Status metricValue(const Entity &entity, const std::string &metric, i64 &out);

class Operations {
    Registry &registry_;
    Journal &journal_;
    Status checkParent(const Entity &entity, const std::string *previousParent) const;
public:
    Operations(Registry &registry, Journal &journal);
    Status registerBody(const Args &args, std::string &out);
    Status update(const Args &args, std::string &out);
    Status remove(const Args &args, std::string &out);
    Status inspect(const Args &args, std::string &out) const;
    Status rollback(const Args &args, std::string &out);
};

struct Stats {
    std::size_t count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 minimum = 0;
    i64 maximum = 0;
};

std::string entityLine(const Entity &entity, int children, const std::string &prefix);
Stats computeStats(const std::vector<i64> &values);
std::string statsLine(const std::string &metric, const Stats &stats);

Status filterCommand(Registry &registry, const Args &args, std::vector<std::string> &lines);
Status leaderboardCommand(Registry &registry, const Args &args, std::vector<std::string> &lines);

}  // namespace engine

#endif
