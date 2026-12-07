#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <algorithm>
#include <iostream>
#include <cstdio>
#include <cmath>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Locked,
    NotDeployed,
    UnknownRifle,
    Kia,
    UnknownCmd
};

const char *statusCode(Status status);

constexpr i64 MIN_SKILL = 1;
constexpr i64 MAX_SKILL = 100;
constexpr i64 MIN_STEALTH = 0;
constexpr i64 MAX_STEALTH = 100;
constexpr i64 MIN_RANGE = 100;
constexpr i64 MAX_RANGE = 2000;
constexpr i64 MIN_DISTANCE = 50;
constexpr i64 MAX_DISTANCE = 2500;
constexpr i64 MAX_STEPS = 4096;
constexpr size_t ID_MIN_LEN = 2;
constexpr size_t ID_MAX_LEN = 20;
constexpr size_t JOURNAL_CAP = 512;
constexpr i64 FILTER_LIMIT_MAX = 500;

const std::string STATUS_READY = "READY";
const std::string STATUS_DEPLOYED = "DEPLOYED";
const std::string STATUS_KIA = "KIA";

struct Fields {
    std::map<std::string, std::string> values;

    bool has(const std::string &key) const;
    const std::string *find(const std::string &key) const;
    bool only(const std::vector<std::string> &allowed) const;
};

struct Operative {
    std::string oid;
    std::string rifle;
    i64 skill = 0;
    i64 stealth = 0;
    i64 range = 0;
    std::string status = STATUS_READY;
    i64 shots = 0;
    i64 hits = 0;
    i64 score = 0;
};

struct LoadoutPatch {
    bool setRifle = false;
    bool setSkill = false;
    bool setStealth = false;
    bool setRange = false;
    std::string rifle;
    i64 skill = 0;
    i64 stealth = 0;
    i64 range = 0;
};

struct Entry {
    i64 seq = 0;
    std::string command;
    std::string arg;
};

struct Summary {
    i64 total = 0;
    i64 ready = 0;
    i64 deployed = 0;
    i64 kia = 0;
    i64 shots = 0;
    i64 hits = 0;
    i64 score = 0;
    i64 meanSkill = 0;
    i64 medianScore = 0;
    i64 spread = 0;
    std::string best = "NONE";
};

std::vector<std::string> tokenize(const std::string &line);
bool decodeFields(const std::vector<std::string> &tokens, Fields &out);
bool isIdentifier(const std::string &value);
bool parseI64(const std::string &text, i64 &out);
bool boundedI64(const std::string &text, i64 low, i64 high, i64 &out);
std::string toUpperAscii(std::string value);
std::string toLowerAscii(std::string value);
std::string formatI64(i64 value);

const std::unordered_map<std::string, i64> &rifleTable();
bool isValidRifle(const std::string &rifle);
i64 rifleBonus(const std::string &rifle);
bool buildOperative(const Fields &fields, const std::string &oid,
                    Operative &out);
i64 skillComponent(i64 skill);
i64 rangeComponent(i64 range);
i64 computePoints(i64 skill, i64 rng, const std::string &rifle);
bool engagementIsHit(i64 skill, i64 stealth, i64 operativeRange,
                     i64 distance);

class Registry {
  public:
    bool insert(const Operative &operative);
    bool has(const std::string &oid) const;
    Operative *find(const std::string &oid);
    size_t count() const;
    const std::vector<std::string> &ids() const;
    std::vector<Operative *> rows();
    void statusCounts(i64 &ready, i64 &deployed, i64 &kia) const;
    void totals(i64 &shots, i64 &hits, i64 &score) const;
    Operative *bestByScore();

  private:
    std::unordered_map<std::string, Operative> rows_;
    std::vector<std::string> order_;
};

class OperationEngine {
  public:
    explicit OperationEngine(Registry &registry);

    Status enlist(const Operative &operative);
    Status reload(Operative *operative, const LoadoutPatch &patch);
    Status engage(Operative *operative, i64 distance, i64 &hit,
                  i64 &points, i64 &total);
    Status standdown(Operative *operative, i64 &shots, i64 &hits);

  private:
    Registry &registry_;
};

class JournalLog {
  public:
    void record(const std::string &command, const std::string &arg);
    std::vector<Entry> tail(i64 steps) const;
    size_t size() const;

  private:
    std::deque<Entry> entries_;
    i64 seq_ = 0;
};

bool matches(const Operative &row, const std::string &status, i64 minSkill);
int compareRows(const Operative &left, const Operative &right,
                const std::string &sortKey);
std::vector<Operative *> sortRows(std::vector<Operative *> rows,
                                  const std::string &sortKey);
std::vector<Operative *> selectRows(Registry &registry,
                                    const std::string &status, i64 minSkill,
                                    const std::string &sortKey, bool hasLimit,
                                    i64 limit);
bool statusIsValid(const std::string &status);
i64 lowerMedian(std::vector<i64> values);
i64 spreadOf(const std::vector<i64> &values);

i64 meanOf(const std::vector<i64> &values);
Summary computeSummary(Registry &registry);
std::string renderStats(const Summary &summary);
std::string renderQuery(const Operative &row);
std::string renderEngage(const std::string &oid, i64 hit, i64 points,
                         i64 total);
std::string renderRow(const Operative &row);
std::string renderFilterResult(size_t count);
std::vector<std::string> renderHistory(const std::vector<Entry> &entries);
i64 summarizeRatio(i64 hits, i64 shots);

}  // namespace engine
