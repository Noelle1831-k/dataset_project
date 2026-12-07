#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct CliError {
    std::string code;
    explicit CliError(const std::string &value) : code(value) {}
};

const int MAX_OBS = 400;
const int MAX_VARS = 6;
const int MAX_K = 10;
const int JOURNAL_LIMIT = 100;
const int MAX_TOKENS = 12;

const i64 MIN_INT = -1000;
const i64 MAX_INT = 1000;
const i64 STRONG_BP = 8000;
const i64 MODERATE_BP = 5000;
const i64 WEAK_BP = 2000;

struct Observation {
    std::string id;
    std::map<std::string, i64> values;
};

struct CorrResult {
    std::string a;
    std::string b;
    i64 n = 0;
    i64 rBp = 0;
    std::string dir;
    std::string klass;
};

struct Stats {
    i64 n = 0;
    i64 meanMu = 0;
    i64 medianMu = 0;
    i64 lowest = 0;
    i64 highest = 0;
    i64 spread = 0;
};

using Snapshot = std::map<std::string, std::map<std::string, i64>>;

std::vector<std::string> splitLine(const std::string &raw);
void splitCommand(const std::vector<std::string> &tokens, std::string &verb,
                  std::vector<std::string> &args);
void decodeKv(const std::vector<std::string> &tokens,
              std::map<std::string, std::string> &pairs);
i64 parseBounded(const std::string &raw, i64 low, i64 high,
                 const std::string &rangeCode);
std::string parseId(const std::string &raw);
std::string parseVar(const std::string &raw);

Observation buildObservation(const std::string &oid,
                             const std::map<std::string, std::string> &pairs);
std::map<std::string, i64> validatePatch(
    const std::map<std::string, std::string> &pairs);
i64 magnitude(i64 rBp);
std::string direction(i64 rBp);
std::string classify(i64 rBp);
std::string summarizeDirection(i64 rBp);

class Registry {
  public:
    size_t count() const;
    bool contains(const std::string &oid) const;
    const Observation &require(const std::string &oid) const;
    void add(const Observation &observation);
    void remove(const std::string &oid);
    int patch(const std::string &oid, const std::map<std::string, i64> &changes);
    std::vector<std::string> ids() const;
    std::vector<Observation> rows() const;
    std::vector<std::string> variables() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

  private:
    std::map<std::string, Observation> rows_;
};

class Journal {
  public:
    Journal();
    size_t depth() const;
    void push(const Snapshot &snapshot);
    Snapshot pop(i64 count, int &restored);
    void clear();

  private:
    std::deque<Snapshot> frames_;
};

std::vector<std::string> applyRegister(Registry &reg, Journal &journal,
                                       const std::map<std::string, std::string> &kv);
std::vector<std::string> applyUpdate(Registry &reg, Journal &journal,
                                     const std::map<std::string, std::string> &kv);
std::vector<std::string> applyRemove(Registry &reg, Journal &journal,
                                     const std::map<std::string, std::string> &kv);
std::vector<std::string> applyRollback(Registry &reg, Journal &journal,
                                       const std::map<std::string, std::string> &kv);

i64 isqrt(i64 value);
i64 truncDiv(i64 numerator, i64 denominator);
std::vector<std::pair<i64, i64>> pairedSeries(const Registry &reg,
                                              const std::string &left,
                                              const std::string &right);
CorrResult correlate(const Registry &reg, const std::string &left,
                     const std::string &right);
std::vector<CorrResult> rankPairs(const Registry &reg, int k);

Stats describe(const std::vector<i64> &values);
std::string formatCorrelate(const CorrResult &entry);
std::string formatReport(const std::string &varName, const Stats &stats);
std::string formatPair(int position, const CorrResult &entry);
std::string formatError(const std::string &code);

int run(std::istream &streamIn, std::ostream &streamOut);

}  // namespace engine
