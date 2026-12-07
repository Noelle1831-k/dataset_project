#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using std::string;
using std::unordered_map;
using std::vector;
using i64 = long long;
constexpr i64 MAX_VALUE = 1000000000000LL;
constexpr i64 SCALE = 1000000LL;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class TokenKind { Num, Ident, Op, Lp, Rp, Comma, Eof };

struct EngineError : std::runtime_error {
    std::string code;
    explicit EngineError(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

struct Token {
    TokenKind kind;
    std::string text;
};

struct Variable {
    std::string name;
    i64 value;
};

struct Calculation {
    std::string calcId;
    std::string expr;
    i64 value;
    std::string band;
};

struct EvalResult {
    std::string expr;
    i64 value;
};

struct Snapshot {
    std::vector<Variable> variables;
    std::vector<Calculation> calculations;
    i64 revision;
    i64 setCount;
    i64 evalCount;
};

struct FilterCriteria {
    bool hasMin;
    bool hasMax;
    bool hasBand;
    i64 minimum;
    i64 maximum;
    std::string band;
    FilterCriteria();
};

struct Report {
    i64 count;
    i64 mean;
    i64 median;
    i64 minimum;
    i64 maximum;
    i64 spread;
};

vector<string> splitLine(const string &line);
bool isIdentifier(const string &text);
i64 parseIntStrict(const string &text);
vector<Token> tokenize(const string &expr);
string normalized(const vector<Token> &tokens);

string bandOf(i64 value);
i64 truncDiv(i64 a, i64 b);
i64 truncMod(i64 a, i64 b);
i64 isqrt(i64 n);
i64 powInt(i64 base, i64 exponent);
i64 log10Floor(i64 n);
i64 exp2(i64 n);
i64 sinDeg(i64 degrees);
i64 cosDeg(i64 degrees);
Calculation buildCalculation(const string &calcId, const string &expr, i64 value);

class Registry {
public:
    void setVariable(const string &name, i64 value);
    const Variable *getVariable(const string &name) const;
    void addCalculation(const Calculation &calc);
    const Calculation *getCalculation(const string &calcId) const;
    vector<Calculation> allCalculations() const;
    Snapshot exportState() const;
    void importState(const Snapshot &state);
    i64 revision() const { return revision_; }
private:
    unordered_map<string, Variable> variables_;
    unordered_map<string, Calculation> calculations_;
    vector<string> order_;
    i64 revision_ = 0;
    i64 setCount_ = 0;
    i64 evalCount_ = 0;
};

class JournalLog {
public:
    void capture(const Registry &registry);
    bool hasSnapshots() const;
    i64 depth() const { return static_cast<i64>(snapshots_.size()); }
    i64 rollback(Registry &registry, i64 steps);
private:
    vector<Snapshot> snapshots_;
    i64 totalRollbacks_ = 0;
};

EvalResult evaluate(Registry &registry, const string &expression);

FilterCriteria parseFilters(const vector<string> &parts);
vector<Calculation> filterCalculations(const vector<Calculation> &records,
                                       const FilterCriteria &criteria);
vector<Calculation> leaderboard(const vector<Calculation> &records, i64 limit);
string formatIds(const vector<Calculation> &records);
string formatRanked(const vector<Calculation> &records);

Report buildReport(const vector<Calculation> &records);
string renderReport(const Report &report);

}  // namespace engine
