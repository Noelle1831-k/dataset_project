#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };
struct Error { std::string code; };

inline const char *status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}
inline void fail(Status status) { throw Error{status_code(status)}; }

struct Parsed {
    std::string command;
    Fields fields;
};

struct Suite {
    std::string sid;
    std::string kind;
    i64 cases = 0;
    i64 coverage = 0;
};

bool lex_parse(const std::string &line, Parsed &out);
i64 lex_int(const std::string &raw, i64 low, i64 high);
std::string lex_id(const std::string &raw);
bool lex_has(const Fields &fields, const std::string &key);
std::string lex_value(const Fields &fields, const std::string &key);
void lex_require_exact(const Fields &fields, std::initializer_list<std::string> required);
void lex_require_subset(const Fields &fields, std::initializer_list<std::string> allowed);

Suite dom_create(const std::string &sid, const std::string &kind, i64 cases, i64 coverage);
void dom_update(Suite &suite, const i64 *cases, const i64 *coverage);
std::vector<Suite> dom_clone(const std::vector<Suite> &rows);

class Registry {
public:
    void add(const Suite &suite);
    bool has(const std::string &sid) const;
    const Suite *find(const std::string &sid) const;
    Suite *find_mutable(const std::string &sid);
    bool remove(const std::string &sid);
    std::vector<Suite> all_rows() const;
    std::size_t count() const;
    i64 total_cases() const;
    std::vector<Suite> snapshot() const;
    void restore(const std::vector<Suite> &rows);
private:
    std::map<std::string, Suite> rows_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t capacity = 64) : capacity_(capacity) {}
    void record(const std::vector<Suite> &rows, const std::string &label);
    bool empty() const;
    std::size_t depth() const;
    std::vector<Suite> rewind(std::size_t steps, std::size_t &actual);
private:
    std::size_t capacity_;
    std::deque<std::vector<Suite>> snapshots_;
    std::deque<std::string> history_;
};

class OperationEngine {
public:
    Registry reg;
    JournalLog journal;
    std::vector<std::string> define(const Fields &fields);
    std::vector<std::string> update(const Fields &fields);
    std::vector<std::string> remove(const Fields &fields);
    std::vector<std::string> rollback(const Fields &fields);
};

std::vector<std::string> srch_filter(const Registry &reg, const Fields &fields);
std::vector<std::string> srch_rank(const Registry &reg, const Fields &fields);
i64 met_score(const Suite &row, const std::string &metric);
std::vector<std::string> met_report(const Registry &reg);
}
