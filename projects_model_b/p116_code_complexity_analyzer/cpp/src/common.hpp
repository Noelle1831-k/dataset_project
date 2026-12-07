#ifndef COMPLEXITY_COMMON_HPP
#define COMPLEXITY_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Range, Unknown, Duplicate, NotFound, Empty };
const char *status_code(Status status);

struct Record {
    std::string ident;
    i64 cyclomatic = 1;
    i64 nesting = 0;
    i64 duplication = 0;
    i64 loc = 1;
    int revisions = 0;
    i64 score() const;
    std::string risk() const;
    std::vector<std::string> suggestions() const;
};

Record revised_record(const Record &base, const std::map<std::string, i64> &updates);

struct ParseResult {
    bool blank = false;
    bool stop = false;
    Status status = Status::Ok;
    std::string command;
    std::map<std::string, std::string> fields;
};

bool lex_identifier(const std::string &text);
ParseResult lex_parse(const std::string &line);
Status lex_parse_int(const std::string &text, i64 low, i64 high, i64 &value);
bool lex_has_exact_keys(const std::map<std::string, std::string> &fields,
                        const std::set<std::string> &allowed);

class Registry {
public:
    bool insert(const Record &record);
    void put(const Record &record);
    const Record *find(const std::string &ident) const;
    bool discard(const std::string &ident);
    std::vector<Record> values() const;
    size_t count() const;
private:
    std::map<std::string, Record> items_;
};

class Journal {
public:
    void record(const std::string &kind, const Record &before, const Record &after,
                bool has_before, bool has_after);
    size_t depth() const;
    Status rollback(Registry &registry, int steps, int &applied);
private:
    struct Entry {
        std::string kind;
        bool has_before = false;
        bool has_after = false;
        Record before;
        Record after;
    };
    std::vector<Entry> entries_;
    size_t limit_ = 10000;
};

struct FilterOptions {
    int top = 5;
    bool has_risk = false;
    std::string risk;
    bool has_min = false;
    i64 min_score = 0;
    bool has_max = false;
    i64 max_score = 0;
};

std::vector<Record> search_select(const std::vector<Record> &records,
                                  const FilterOptions &options);

std::string metrics_rank(int position, const Record &record);
std::string metrics_inspection(const Record &record);
std::string metrics_report(const std::vector<Record> &records);

struct Result {
    bool ok = true;
    std::vector<std::string> lines;
};

class OperationEngine {
public:
    Result execute(const std::string &command,
                   const std::map<std::string, std::string> &fields);
private:
    Result reg_register(const std::map<std::string, std::string> &fields);
    Result reg_update(const std::map<std::string, std::string> &fields);
    Result reg_remove(const std::map<std::string, std::string> &fields);
    Result reg_rollback(const std::map<std::string, std::string> &fields);
    Result reg_inspect(const std::map<std::string, std::string> &fields);
    Result reg_leaderboard(const std::map<std::string, std::string> &fields);
    Result reg_report(const std::map<std::string, std::string> &fields);
    Registry registry_;
    Journal journal_;
};

Result ok_lines(const std::vector<std::string> &lines);
Result error_result(Status status);

}

#endif
