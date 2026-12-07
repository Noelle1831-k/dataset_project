#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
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

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MAX_SPECIES = 1024;
constexpr i64 MAX_OBS = 2048;
constexpr i64 MAX_JOURNAL = 2048;
constexpr i64 MAX_LEADERBOARD = 50;
constexpr i64 COUNT_LOW = 1;
constexpr i64 COUNT_HIGH = 99;
constexpr i64 CONF_LOW = 0;
constexpr i64 CONF_HIGH = 100;
constexpr i64 RARITY_LOW = 1;
constexpr i64 RARITY_HIGH = 5;
constexpr i64 RARE_RARITY = 4;

struct Species {
    std::string sid;
    std::string name;
    std::string kind;
    std::string habitat;
    i64 rarity = 0;
};

struct Observation {
    std::string oid;
    std::string sid;
    i64 count = 0;
    i64 conf = 0;
    std::string weather;
    i64 points = 0;
};

struct JournalEntry {
    std::string kind;
    std::string id;
    Observation saved;
};

struct Filters {
    bool hasHabitat = false;
    std::string habitat;
    bool hasKind = false;
    std::string kind;
    bool hasMin = false;
    i64 minConf = 0;
    bool hasMax = false;
    i64 maxConf = 0;
};

struct RankRow {
    std::string sid;
    std::string name;
    i64 rarity = 0;
    i64 points = 0;
    i64 observations = 0;
};

struct Summary {
    i64 species = 0;
    i64 observations = 0;
    i64 units = 0;
    i64 points = 0;
    i64 meanConfBp = 0;
    i64 medianConf = 0;
    i64 p90Conf = 0;
    i64 rareObs = 0;
    std::string topHabitat = "none";
};

struct OpResult {
    bool ok = false;
    std::string code;
    std::string id;
    i64 value = 0;
    i64 undone = 0;
    i64 depth = 0;
};

std::vector<std::string> splitLine(const std::string &line);
bool isId(const std::string &text);
bool parseTokens(const std::vector<std::string> &tokens,
                 std::map<std::string, std::string> &out);
bool toInt(const std::string &text, i64 low, i64 high, i64 &value);
bool hasExactKeys(const std::map<std::string, std::string> &kv,
                  std::initializer_list<const char *> keys);
bool hasOnlyKeys(const std::map<std::string, std::string> &kv,
                 std::initializer_list<const char *> keys);

bool isKind(const std::string &value);
bool isHabitat(const std::string &value);
bool isWeather(const std::string &value);
i64 scorePoints(i64 rarity, i64 count, i64 conf);
bool buildSpecies(const std::map<std::string, std::string> &kv, Species &out);
bool buildObservation(const std::map<std::string, std::string> &kv,
                      const Species &species, Observation &out);
Observation cloneObservation(const Observation &source);

class Registry {
public:
    i64 speciesCount() const;
    const Species *getSpecies(const std::string &sid) const;
    bool addSpecies(const Species &entry);
    bool dropSpecies(const std::string &sid);
    const Observation *getObservation(const std::string &oid) const;
    bool addObservation(const Observation &entry);
    bool dropObservation(const std::string &oid);
    bool replaceObservation(const Observation &entry);
    std::vector<Observation> observationsFor(const std::string &sid) const;
    std::vector<Observation> allObservations() const;
    std::vector<std::string> speciesIds() const;

private:
    std::unordered_map<std::string, Species> species_;
    std::unordered_map<std::string, Observation> observations_;
    std::unordered_map<std::string, std::vector<std::string>> bySpecies_;
    i64 speciesTotal_ = 0;
    i64 obsTotal_ = 0;
};

class Journal {
public:
    explicit Journal(i64 capacity = MAX_JOURNAL);
    void push(const JournalEntry &entry);
    i64 depth() const;
    bool popLast(JournalEntry &out);
    bool empty() const;

private:
    std::deque<JournalEntry> entries_;
    i64 capacity_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    OpResult registerSpecies(const std::map<std::string, std::string> &kv);
    OpResult observe(const std::map<std::string, std::string> &kv);
    OpResult update(const std::map<std::string, std::string> &kv);
    OpResult remove(const std::map<std::string, std::string> &kv);
    OpResult rollback(const std::map<std::string, std::string> &kv);

private:
    void revert(const JournalEntry &entry);
    Registry &registry_;
    Journal &journal_;
};

bool parseFilters(const std::map<std::string, std::string> &kv,
                  bool allowConfidence, Filters &out);
std::vector<Observation> selectObservations(const Registry &registry,
                                            const Filters &filters);
std::vector<RankRow> rankSpecies(const Registry &registry, i64 limit,
                                 const Filters &filters);

i64 medianConf(const std::vector<i64> &values);
i64 percentile90Conf(const std::vector<i64> &values);
Summary summarize(const Registry &registry,
                  const std::vector<Observation> &observations);
std::string renderReport(const Summary &summary);
std::vector<std::string> renderLeaderboard(const std::vector<RankRow> &rows);

}  // namespace engine

#endif
