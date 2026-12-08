#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct Route {
    std::string rid;
    std::string mode;
    i64 dist_m = 0;
    i64 dur_min = 0;
    i64 cost_cents = 0;
};

struct Field {
    std::string key;
    std::string value;
};

struct Request {
    std::string verb;
    std::vector<Field> fields;
};

struct ValueSet {
    std::unordered_map<std::string, i64> nums;
    std::unordered_map<std::string, std::string> texts;
};

bool hasKey(const ValueSet &values, const std::string &key);
bool hasNum(const ValueSet &values, const std::string &key);
bool hasText(const ValueSet &values, const std::string &key);
i64 numValue(const ValueSet &values, const std::string &key);
std::string textValue(const ValueSet &values, const std::string &key);

enum class FieldKind { Int, Id, Mode, Choice };

struct FieldSpec {
    FieldKind kind = FieldKind::Int;
    i64 low = 0;
    i64 high = 0;
    std::vector<std::string> options;
    std::string code;
};

using Schema = std::unordered_map<std::string, FieldSpec>;

bool isBlankLine(const std::string &line);
bool tokenizeLine(const std::string &line, Request &out, std::string &err);
bool decodeInt(const std::string &raw, i64 low, i64 high, i64 &out);
bool decodeId(const std::string &raw, std::string &out);
bool decodeMode(const std::string &raw, std::string &out);
bool decodeChoice(const std::string &raw, const std::vector<std::string> &options,
                  std::string &out);
bool decodeRequest(const std::vector<Field> &fields, const Schema &schema,
                   const std::vector<std::string> &required, ValueSet &out,
                   std::string &err);

const std::vector<std::string> &domModes();
bool domValidMode(const std::string &mode);
i64 domEfficiency(const Route &route);
bool domInvariant(const Route &route);
bool domFieldBounds(const std::string &field, i64 &low, i64 &high);
Route domBuild(const ValueSet &values);

using Snapshot = std::map<std::string, Route>;

struct Registry {
    std::unordered_map<std::string, Route> routes;
    std::map<std::string, i64> mode_counts;
};

void regInit(Registry &reg);
bool regHas(const Registry &reg, const std::string &rid);
const Route *regFind(const Registry &reg, const std::string &rid);
void regAdd(Registry &reg, const Route &route);
bool regUpdate(Registry &reg, const std::string &rid, const std::string &field, i64 value);
bool regRemove(Registry &reg, const std::string &rid);
std::vector<Route> regOrdered(const Registry &reg);
void regTotals(const Registry &reg, i64 &dist, i64 &dur, i64 &cost);
Snapshot regSnapshot(const Registry &reg);
void regRestore(Registry &reg, const Snapshot &snap);
i64 regModeCount(const Registry &reg, const std::string &mode);

struct JournalEntry {
    std::string label;
    Snapshot state;
};

struct Journal {
    std::deque<JournalEntry> entries;
};

void jrnInit(Journal &journal);
void jrnRecord(Journal &journal, const std::string &label, const Snapshot &state, std::size_t keep);
i64 jrnDepth(const Journal &journal);
bool jrnUndo(Journal &journal, i64 n, Snapshot &state, std::string &err, i64 &actual);

struct Engine {
    Registry registry;
    Journal journal;
};

void opsInit(Engine &engine);
bool opsIsMutation(const std::string &verb);
void opsApply(Engine &engine, const Request &request, std::vector<std::string> &lines);
const Schema &opsAddSchema();
const Schema &opsUpdateSchema();
const Schema &opsIdSchema();
const Schema &opsRollbackSchema();
const Schema &opsFilterSchema();
const Schema &opsRankSchema();

bool srchMatches(const Route &route, const ValueSet &values);
bool srchLess(const Route &left, const Route &right, const std::string &mode);
void srchFilter(const Registry &reg, const ValueSet &values, std::vector<std::string> &lines);
void srchRank(const Registry &reg, const ValueSet &values, std::vector<std::string> &lines);

std::string metRouteLine(const Route &route);
i64 metMean(const std::vector<i64> &scores);
i64 metMedian(std::vector<i64> scores);
i64 metPercentile(std::vector<i64> scores, i64 pct);
void metReport(const Registry &reg, std::vector<std::string> &lines);
void metInspect(const Registry &reg, const std::string &rid, std::vector<std::string> &lines);

int run(std::istream &in, std::ostream &out);

}  // namespace engine

#endif
