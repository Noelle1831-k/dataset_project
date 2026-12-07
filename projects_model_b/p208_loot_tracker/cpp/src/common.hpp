#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Code {
    Ok = 0,
    Syntax,
    BadArg,
    DupId,
    NotFound,
    Capacity,
    NoHistory,
    Empty,
    UnknownCmd,
    Internal,
};

const char *codeName(Code code);

struct ProtocolError {
    Code code;
};

constexpr i64 kCapacity = 64;
constexpr i64 kQtyMin = 1;
constexpr i64 kQtyMax = 999;
constexpr i64 kValueMin = 1;
constexpr i64 kValueMax = 100000;
constexpr i64 kExpiresMax = 1000000;
constexpr i64 kClockMax = 1000000;
constexpr i64 kMaxKeyLen = 16;
constexpr i64 kMaxValueLen = 24;
constexpr i64 kMaxIntDigits = 9;

struct Item {
    std::string id;
    std::string category;
    i64 qty = 0;
    i64 value = 0;
    i64 expires = 0;
    i64 seq = 0;
};

struct Pairs {
    std::map<std::string, std::string> data;

    bool has(const std::string &key) const { return data.count(key) != 0; }
    const std::string &value(const std::string &key) const { return data.find(key)->second; }
    void require(const std::vector<std::string> &keys) const;
    void rejectOthers(const std::vector<std::string> &allowed) const;
};

struct FilterSpec {
    bool hasCategory = false;
    bool hasMinQty = false;
    bool hasMaxValue = false;
    bool hasStatus = false;
    std::string category;
    std::string status;
    i64 minQty = 0;
    i64 maxValue = 0;
};

struct Summary {
    i64 count = 0;
    i64 qty = 0;
    i64 value = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 expired = 0;
    i64 active = 0;
};

bool tokenizeLine(const std::string &line, std::vector<std::string> &out);
Pairs parsePairs(const std::vector<std::string> &tokens);
i64 decodeInt(const std::string &raw, i64 low, i64 high);
std::string decodeId(const std::string &raw);
std::string decodeEnum(const std::string &raw, const std::vector<std::string> &allowed);

const std::vector<std::string> &categories();
const std::vector<std::string> &statuses();
const std::vector<std::string> &sortKeys();

i64 itemTotal(const Item &item);
std::string statusOf(const Item &item, i64 clock);
std::string describeItem(const Item &item, i64 clock);
Item buildItem(const Pairs &pairs, i64 seq);
std::map<std::string, i64> validatePatch(const Pairs &pairs);

class Registry {
public:
    i64 size() const { return static_cast<i64>(items_.size()); }
    i64 nextSequence() { sequence_ += 1; return sequence_; }
    bool has(const std::string &id) const { return items_.count(id) != 0; }
    Item *get(const std::string &id);
    const Item *get(const std::string &id) const;
    void insert(const Item &item) { items_[item.id] = item; }
    bool remove(const std::string &id);
    std::vector<Item> ordered() const;
    i64 totalUnits() const;
    i64 totalWorth() const;
    i64 expiredCount(i64 clock) const;

private:
    std::unordered_map<std::string, Item> items_;
    i64 sequence_ = 0;
};

i64 registryRemaining(const Registry &registry);
std::vector<Item> registrySnapshot(const Registry &registry);
const Item *registryFind(const Registry &registry, const std::string &id);

class Journal {
public:
    explicit Journal(std::size_t limit) : limit_(limit) {}
    std::size_t depth() const { return entries_.size(); }
    void recordCreate(const Item &item);
    void recordUpdate(const std::string &id, const Item &before);
    void recordRemove(const Item &item);
    i64 revert(Registry &registry, i64 count);

private:
    enum class Kind { Create, Update, Remove };
    struct Entry {
        Kind kind;
        Item snapshot;
    };

    void push(Kind kind, const Item &snapshot);
    std::deque<Entry> entries_;
    std::size_t limit_;
};

i64 journalReplay(Journal &journal, Registry &registry, i64 count);

class OperationEngine {
public:
    OperationEngine() : journal_(static_cast<std::size_t>(kCapacity)) {}

    std::vector<std::string> doRegister(const Pairs &pairs);
    std::vector<std::string> doUpdate(const Pairs &pairs);
    std::vector<std::string> doRemove(const Pairs &pairs);
    std::vector<std::string> doTick(const Pairs &pairs);
    std::vector<std::string> doRollback(const Pairs &pairs);

    Registry &registry() { return registry_; }
    const Registry &registry() const { return registry_; }
    i64 clock() const { return clock_; }

private:
    Registry registry_;
    Journal journal_;
    i64 clock_ = 0;
};

std::vector<std::string> runOperation(OperationEngine &engine, const std::string &word,
                                  const Pairs &pairs);

FilterSpec parseFilter(const Pairs &pairs);
bool matchesFilter(const Item &item, const FilterSpec &spec, i64 clock);
std::vector<Item> selectItems(const Registry &registry, const FilterSpec &spec, i64 clock);
std::vector<std::string> renderFilter(const std::vector<Item> &chosen, i64 clock);
std::pair<i64, std::string> parseLeaderboard(const Pairs &pairs);
std::vector<std::string> buildLeaderboard(const Registry &registry, i64 rank, const std::string &sortKey);

i64 percentile(const std::vector<i64> &values, i64 step);
i64 medianOf(const std::vector<i64> &values);
bool evaluateMetrics(const std::vector<Item> &items, i64 clock, Summary &out);
std::string renderReport(const Summary &summary);

}  // namespace engine
