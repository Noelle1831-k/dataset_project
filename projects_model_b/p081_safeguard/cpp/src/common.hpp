#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 POSTURE_MIN = 0;
constexpr i64 POSTURE_MAX = 100;
constexpr i64 SEV_MIN = 1;
constexpr i64 SEV_MAX = 5;
constexpr i64 RISK_MAX = 10000;
constexpr i64 QUARANTINE_RISK = 7000;
constexpr i64 PENALTY_PER_SEV = 260;
constexpr i64 PENALTY_CAP = 4000;
constexpr i64 DEPTH_MIN = 1;
constexpr i64 DEPTH_MAX = 3;
constexpr i64 STEPS_MIN = 1;
constexpr i64 STEPS_MAX = 100;
constexpr i64 RANK_DEFAULT_K = 5;
constexpr i64 RANK_MAX_K = 50;

struct Device {
    std::string devId;
    std::string devType;
    i64 posture = 0;
    i64 sevSum = 0;
    i64 threats = 0;
    i64 risk = 0;
    i64 blocked = 0;
    i64 seq = 0;
};

struct Fields {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const { return values.find(key) != values.end(); }
    std::string get(const std::string &key) const {
        std::map<std::string, std::string>::const_iterator it = values.find(key);
        return it == values.end() ? std::string() : it->second;
    }
};

struct Parsed {
    std::string command;
    Fields fields;
};

struct JournalEntry {
    std::string devId;
    bool hadPrior = false;
    Device prior;
};

struct Journal {
    std::vector<JournalEntry> entries;
    i64 replays = 0;
};

struct Registry {
    std::unordered_map<std::string, Device> index;
    i64 enrolled = 0;
    i64 removed = 0;
};

struct ScanProfile {
    i64 exposure = 0;
    i64 coverage = 0;
    std::string verdict;
};

struct MetricsReport {
    i64 count = 0;
    i64 blocked = 0;
    i64 threats = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 maxRisk = 0;
    i64 p90 = 0;
};

struct RankQuery {
    bool hasType = false;
    std::string type;
    bool hasMin = false;
    i64 minPosture = 0;
    bool hasMax = false;
    i64 maxRisk = 0;
    i64 k = RANK_DEFAULT_K;
};

bool tokenize(const std::string &line, Parsed &out);
bool decodeId(const std::string &text, std::string &out);
bool decodeInt(const std::string &text, i64 &out);
bool checkShape(const Fields &fields, const std::vector<std::string> &allowed,
                const std::vector<std::string> &required, std::string &err);

i64 clampValue(i64 value, i64 low, i64 high);
bool isDeviceType(const std::string &type);
void recompute(Device &device);
Device createDevice(const std::string &devId, const std::string &devType, i64 posture, i64 seq);
void applyPosture(Device &device, i64 posture, i64 seq);
void applyThreat(Device &device, i64 sev, i64 seq);

Device *registryGet(Registry &reg, const std::string &devId);
bool registryHas(const Registry &reg, const std::string &devId);
void registryAdd(Registry &reg, const Device &device);
bool registryRemove(Registry &reg, const std::string &devId);
void registryRestore(Registry &reg, const Device &device);
std::vector<Device> registryOrdered(const Registry &reg);
i64 registryTotalThreats(const Registry &reg);
i64 registryBlocked(const Registry &reg);

void journalRecord(Journal &journal, const std::string &devId, const Device *prior);
std::vector<std::string> opRollback(Registry &reg, Journal &journal, i64 &seq, const Fields &fields);

bool parseRankBounds(const Fields &fields, RankQuery &query, std::string &err);
bool searchRank(const std::vector<Device> &devices, const RankQuery &query,
                std::vector<Device> &rows, i64 &total);
std::vector<std::string> renderRank(const std::vector<Device> &rows, i64 total);

ScanProfile scanProfile(const Device &device, i64 depth);
MetricsReport evaluateMetrics(const std::vector<Device> &devices);
std::vector<std::string> renderReport(const MetricsReport &report);

std::vector<std::string> opEnroll(Registry &reg, Journal &journal, i64 &seq, const Fields &fields);
std::vector<std::string> opUpdate(Registry &reg, Journal &journal, i64 &seq, const Fields &fields);
std::vector<std::string> opThreat(Registry &reg, Journal &journal, i64 &seq, const Fields &fields);
std::vector<std::string> opScan(Registry &reg, const Fields &fields);

}  // namespace engine

#endif
