#pragma once

#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using KeyMap = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ParseInt {
    bool ok;
    i64 value;
    std::string error;
};

struct ParseText {
    bool ok;
    std::string value;
    std::string error;
};

struct LineInput {
    bool ok;
    std::string command;
    KeyMap pairs;
    std::string error;
};

struct Asset {
    std::string asset_id;
    std::string kind;
    i64 criticality = 0;
    i64 exposure = 0;
    i64 threat = 0;
};

struct JournalEntry {
    std::string operation;
    std::string asset_id;
    bool has_before = false;
    Asset before;
};

struct Outcome {
    bool ok;
    std::vector<std::string> lines;
    std::string error;
};

LineInput tokenizeLine(const std::string& line);
ParseInt parseIntValue(const std::string& raw);
ParseText parseIdValue(const std::string& raw);
ParseInt parseBounded(const KeyMap& pairs, const std::string& key,
                      i64 low, i64 high, bool has_default, i64 fallback);
std::string rejectUnknown(const KeyMap& pairs, std::initializer_list<const char*> allowed);
std::string requireKeys(const KeyMap& pairs, std::initializer_list<const char*> required);

std::string normalizeKind(const std::string& raw);
std::string parseStatus(const std::string& raw);
Asset createAsset(const std::string& asset_id, const std::string& kind,
                  i64 criticality, i64 exposure, i64 threat);
bool invariantOk(const Asset& asset);
i64 riskOf(const Asset& asset);
std::string statusOf(const Asset& asset);
std::string classify(i64 score);

class Registry {
public:
    bool put(const Asset& asset);
    const Asset* get(const std::string& asset_id) const;
    bool contains(const std::string& asset_id) const;
    bool remove(const std::string& asset_id);
    std::vector<Asset> allAssets() const;
    std::size_t size() const;
    int alertCount() const;
    void stateCounts(int& safe, int& watch, int& alert) const;

private:
    std::unordered_map<std::string, Asset> items_;
};

class JournalLog {
public:
    void record(const std::string& operation, const std::string& asset_id,
                bool has_before, const Asset& before);
    bool pop(JournalEntry& entry);
    std::size_t size() const;
    bool empty() const;
    std::string lastOperation() const;

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Outcome registerAsset(const KeyMap& pairs);
    Outcome updateAsset(const KeyMap& pairs);
    Outcome removeAsset(const KeyMap& pairs);
    Outcome rollback(const KeyMap& pairs);
    const Registry& registry() const;

private:
    Registry& registry_;
    JournalLog& journal_;
};

std::vector<Asset> filterAssets(const Registry& registry, const std::string& kind,
                                const std::string& status, bool has_min, i64 min_risk,
                                bool has_max, i64 max_risk);
std::vector<Asset> leaderboardAssets(const Registry& registry, i64 limit);
void riskExtremes(const Registry& registry, i64& minimum, i64& maximum);

struct Summary {
    i64 total = 0;
    i64 safe = 0;
    i64 watch = 0;
    i64 alert = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
};

Summary summaryOf(const Registry& registry);
int alertCount(const Registry& registry);
std::string formatSummary(const Summary& values);
std::string formatAsset(const Asset& asset);
std::string formatRank(i64 rank, const Asset& asset);
std::string formatReport(const Asset& asset);

}  // namespace engine
