#ifndef P418_COMMON_HPP
#define P418_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int ACUITY_MIN = 0;
constexpr int ACUITY_MAX = 100;
constexpr int WEIGHT_MIN = 1;
constexpr int WEIGHT_MAX = 1000;
constexpr int MAX_RECORDS = 256;
constexpr int JOURNAL_CAP = 64;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Limit,
    Syntax,
    Value,
    BadField,
    BadRange,
};

struct Condition {
    std::string cid;
    std::string name;
    int acuity = 0;
    int weight = 0;
    std::vector<std::string> symptoms;
};

int riskIndex(int acuity, int weight);
std::string riskBand(int risk);
int conditionRisk(const Condition& cond);
std::string conditionBand(const Condition& cond);
Condition copyCondition(const Condition& cond);

std::vector<std::string> tokenize(const std::string& line);
bool validId(const std::string& text);
bool validName(const std::string& text);
bool validSymptom(const std::string& text);
Status decodeBound(const std::string& text, i64 low, i64 high, i64& out);
Status decodeSymptoms(const std::string& text, std::vector<std::string>& out);
Status decodeFields(const std::vector<std::string>& tokens,
                    std::vector<std::pair<std::string, std::string>>& out);

struct Registry {
    std::map<std::string, Condition> items;

    int count() const;
    const Condition* get(const std::string& cid) const;
    bool add(const Condition& cond);
    bool replace(const Condition& cond);
    bool remove(const std::string& cid);
    std::vector<std::string> ids() const;
    std::vector<Condition> values() const;
    std::vector<std::string> symptomUnion() const;
    std::vector<Condition> snapshot() const;
    void restore(const std::vector<Condition>& frame);
};

struct Journal {
    std::deque<std::vector<Condition>> frames;

    int depth() const;
    void record(const Registry& registry);
    int rollback(Registry& registry, int steps);
    void clear();
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> registerCmd(const std::vector<std::string>& args);
    std::vector<std::string> updateCmd(const std::vector<std::string>& args);
    std::vector<std::string> removeCmd(const std::vector<std::string>& args);
    std::vector<std::string> rollbackCmd(const std::vector<std::string>& args);

private:
    Registry& registry_;
    Journal& journal_;
};

struct Candidate {
    Condition cond;
    int score = 0;
    int matched = 0;
};

std::vector<Candidate> rankCandidates(const Registry& registry,
                                      const std::set<std::string>& query);
std::vector<std::string> analyze(const Registry& registry,
                                 const std::set<std::string>& query);
std::vector<std::string> filterConditions(const Registry& registry, int low, int high,
                                         const std::string& symptom,
                                         const std::string& order);
const std::vector<std::string>& sortOrders();

struct Summary {
    int count = 0;
    int mean = 0;
    int median = 0;
    int p90 = 0;
    int outliers = 0;
    int symptoms = 0;
    int highRisk = 0;
};

Summary evaluateMetrics(const Registry& registry);
std::string renderReport(const Summary& summary);
std::vector<std::string> buildReport(const Registry& registry);

}  // namespace engine

#endif
