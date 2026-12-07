#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Range, Dup };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

struct Territory {
    std::string id;
    std::string region;
    std::string segment;
    std::string product;
    i64 quota = 0;
    std::string rep;
    i64 revenue = 0;
    i64 customers = 0;
    i64 share = 0;
};

struct PairTable {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const;
    std::string get(const std::string &key, const std::string &fallback) const;
};

struct NumericUpdates {
    bool hasQuota = false;
    i64 quota = 0;
    bool hasRevenue = false;
    i64 revenue = 0;
    bool hasCustomers = false;
    i64 customers = 0;
    bool hasShare = false;
    i64 share = 0;
    bool hasRep = false;
    std::string rep;
};

struct LeaderboardFilter {
    bool hasRegion = false;
    std::string region;
    bool hasSegment = false;
    std::string segment;
    bool hasProduct = false;
    std::string product;
    bool hasMinScore = false;
    i64 minScore = 0;
};

struct Report {
    i64 count = 0;
    i64 quota = 0;
    i64 revenue = 0;
    i64 customers = 0;
    i64 attainment = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 low = 0;
    i64 history = 0;
};

class Registry {
public:
    struct Snapshot {
        std::unordered_map<std::string, Territory> items;
        i64 totalRegistered = 0;
        i64 totalRemoved = 0;
    };

    bool has(const std::string &id) const;
    Territory get(const std::string &id) const;
    void add(const Territory &entity);
    void replace(const Territory &entity);
    Territory remove(const std::string &id);
    std::vector<Territory> entities() const;
    size_t count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);

private:
    std::unordered_map<std::string, Territory> items_;
    i64 totalRegistered_ = 0;
    i64 totalRemoved_ = 0;
};

class Journal {
public:
    void record(const Registry &registry, const std::string &action,
                const std::string &target);
    bool undo(Registry &registry, i64 steps);
    size_t depth() const;

private:
    struct Entry {
        Registry::Snapshot snapshot;
        std::string action;
        std::string target;
    };
    std::deque<Entry> entries_;
};

class OperationEngine {
public:
    std::string registerTerritory(const PairTable &pairs);
    std::string updateTerritory(const PairTable &pairs);
    std::string removeTerritory(const PairTable &pairs);
    std::string rollback(const PairTable &pairs);
    size_t historyDepth() const;
    Registry &registry();
    const Registry &registry() const;

private:
    std::string statusLine(const std::string &verb, const std::string &id);
    Registry registry_;
    Journal journal_;
};

std::vector<std::string> tokenizeLine(const std::string &line);
PairTable parsePairs(const std::vector<std::string> &tokens,
                     const std::vector<std::string> &allowed);
i64 parseIntToken(const std::string &raw);
i64 parseIntArg(const std::string &raw, i64 low, i64 high);
std::string normalizeCode(const std::string &value);
std::string normalizeRep(const std::string &value);
bool validToken(const std::string &value, size_t limit);

void checkRange(i64 value, i64 low, i64 high);
Territory makeTerritory(const std::string &id, const std::string &region,
                        const std::string &segment, const std::string &product,
                        i64 quota, const std::string &rep, i64 revenue,
                        i64 customers, i64 share);
Territory applyUpdates(const Territory &entity, const NumericUpdates &updates);
i64 attainmentBps(const Territory &entity);
i64 customerBps(const Territory &entity);
i64 territoryScore(const Territory &entity);
std::string coverageLabel(i64 score);

std::vector<Territory> rankEntities(const Registry &registry,
                                    const LeaderboardFilter &filter, i64 limit);
std::string renderLeaderboard(const std::vector<Territory> &rows);

Report computeReport(const std::vector<Territory> &entities, size_t historyDepth);
std::string formatReport(const Report &report);
}  // namespace engine
