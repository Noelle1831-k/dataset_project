#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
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
using std::deque;
using std::map;
using std::string;
using std::unordered_map;
using std::vector;

enum class Status { Ok, BadArg, Syntax, OutOfRange, NotFound, Duplicate, Policy, Empty, Rollback };

struct Token {
    string cmd;
    vector<string> pos;
    map<string, string> kv;
    bool duplicateKey;
    Token() : duplicateKey(false) {}
};

struct Vendor {
    string vid;
    string name;
    string category;
    string status;
    int tier;
    i64 spend;
    i64 seq;
    vector<int> scores;
    Vendor();
    i64 perf() const;
    i64 risk() const;
};

namespace domain {
constexpr int MAX_NAME = 32;
constexpr int MAX_CATEGORY = 20;
constexpr int MAX_ID = 20;
constexpr i64 SPEND_MAX = 10000000LL;
constexpr int SCORE_MAX = 100;
constexpr int TIER_MIN = 1;
constexpr int TIER_MAX = 4;
constexpr const char *STATUS_ACTIVE = "ACTIVE";
constexpr const char *STATUS_PROBATION = "PROBATION";
constexpr const char *STATUS_SUSPENDED = "SUSPENDED";
bool validStatus(const string &text);
int statusRank(const string &status);
int tierRisk(int tier);
bool ratingBlocked(const string &status);
string nextStatus(const string &current, int score, i64 spend, const vector<int> &scores);
bool isUpdateField(const string &key);
}  // namespace domain

vector<string> splitWords(const string &line);
string trimLine(const string &line);
bool validCell(const string &text, int maxLen);
bool validIdent(const string &text, int maxLen);
bool decodeInt(const string &text, i64 low, i64 high, i64 &out);
Token tokenize(const string &line);
vector<string> fail(const string &code, const string &detail);

class Repository {
public:
    unordered_map<string, Vendor> vendors;
    map<string, i64> statusCounts;
    i64 seq;
    i64 totalSpend;
    i64 added;
    i64 removed;
    Repository();
    i64 nextSeq();
    bool has(const string &vid) const;
    Vendor *get(const string &vid);
    void insert(const Vendor &vendor);
    bool drop(const string &vid);
    void restatus(Vendor &vendor, const string &newStatus);
    void respend(Vendor &vendor, i64 newSpend);
    int count() const;
    vector<Vendor> ordered() const;
    vector<Vendor> snapshot() const;
    void restore(const vector<Vendor> &snapshot);
    i64 spendTotal() const;
    i64 statusCount(const string &status) const;
};

class JournalLog {
public:
    explicit JournalLog(int limit = 4096);
    void record(const string &tag, const vector<Vendor> &snapshot);
    int depth() const;
    bool canRollback(int steps) const;
    int rollback(int steps, vector<Vendor> &target);
    string lastTag() const;
    i64 pushedCount() const;
    i64 rollbackCount() const;

private:
    struct Entry {
        string tag;
        vector<Vendor> snapshot;
    };
    deque<Entry> records;
    int cap;
    i64 pushed;
    i64 rollbacks;
};

vector<string> opRegister(Repository &reg, JournalLog &jrn, const Token &tok);
vector<string> opUpdate(Repository &reg, JournalLog &jrn, const Token &tok);
vector<string> opRemove(Repository &reg, JournalLog &jrn, const Token &tok);
vector<string> opRate(Repository &reg, JournalLog &jrn, const Token &tok);
vector<string> opRollback(Repository &reg, JournalLog &jrn, const Token &tok);

int compareField(const Vendor &left, const Vendor &right, const string &key);
vector<string> handleFilter(Repository &reg, JournalLog &jrn, const Token &tok);

i64 meanOf(const vector<i64> &values);
i64 medianOf(const vector<i64> &values);
i64 percentileOf(const vector<i64> &values, int pct);
vector<string> handleReport(Repository &reg, JournalLog &jrn, const Token &tok);
}  // namespace engine

#endif
