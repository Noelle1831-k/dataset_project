#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

extern const char *const KINDS[6];
extern const int KIND_COUNT;

struct Tokens {
    std::string cmd;
    std::vector<std::string> args;
};

bool lex_line(const std::string &line, Tokens &out, std::string &err);
bool lex_int(const std::string &raw, i64 low, i64 high, i64 &out, std::string &err);
bool lex_id(const std::string &raw, std::string &out, std::string &err);
bool lex_name(const std::string &raw, std::string &out, std::string &err);
bool lex_kind(const std::string &raw, std::string &out, std::string &err);
bool lex_flag(const std::string &raw, i64 &out, std::string &err);

struct Body {
    std::string id;
    std::string name;
    std::string kind;
    i64 orbit = 0;
    i64 mass = 0;
    i64 hazard = 0;

    std::string tier() const;
    i64 score() const;
    std::string row() const;
    std::string line() const;
};

bool build_body(const std::vector<std::string> &args, Body &out, std::string &err);
bool decode_field(const std::string &field, std::string &err);
bool decode_field_value(const std::string &field, const std::string &raw,
                        std::string &str_out, i64 &num_out, bool &is_text,
                        std::string &err);

class Registry {
public:
    Registry();
    i64 count() const;
    bool has(const std::string &id) const;
    const Body *get(const std::string &id) const;
    bool add(const Body &body);
    void replace(const Body &body);
    bool remove(const std::string &id, Body &out);
    std::vector<Body> values() const;
    i64 kind_count(const std::string &kind) const;

private:
    std::unordered_map<std::string, Body> bodies_;
    std::unordered_map<std::string, i64> counts_;
};

struct Entry {
    std::string action;
    std::string id;
    bool has_before = false;
    bool has_after = false;
    Body before;
    Body after;
};

class Journal {
public:
    Journal();
    void record(const std::string &action, const std::string &id,
                const Body *before, const Body *after);
    i64 revisions() const;
    i64 revisions_for(const std::string &id) const;
    bool rollback(Registry &registry, i64 steps, i64 &remaining);

private:
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    std::vector<std::string> handle(const std::string &cmd,
                                    const std::vector<std::string> &args);
    Registry &registry();
    const Registry &registry() const;

private:
    std::vector<std::string> do_register(const std::vector<std::string> &args);
    std::vector<std::string> do_update(const std::vector<std::string> &args);
    std::vector<std::string> do_remove(const std::vector<std::string> &args);
    std::vector<std::string> do_probe(const std::vector<std::string> &args);
    std::vector<std::string> do_quiz(const std::vector<std::string> &args);
    std::vector<std::string> do_rollback(const std::vector<std::string> &args);
    std::vector<std::string> do_report(const std::vector<std::string> &args);
    std::vector<std::string> do_inspect(const std::vector<std::string> &args);

    Registry registry_;
    Journal journal_;
};

struct FilterSpec {
    std::string kind;
    bool has_kind = false;
    i64 min_orbit = 0;
    i64 max_orbit = 100000;
    i64 min_hazard = 0;
    std::string sort_key = "id";
    i64 desc = 0;
    i64 limit = 50;
};

bool parse_filter(const std::vector<std::string> &args, FilterSpec &spec, std::string &err);
std::vector<std::string> run_filter(const Registry &registry,
                                    const std::vector<std::string> &args);
std::vector<std::string> run_leaderboard(const Registry &registry,
                                         const std::vector<std::string> &args);

std::string grade_for(i64 bp);
struct Stats {
    i64 count = 0;
    i64 avg_hazard = 0;
    i64 median_orbit = 0;
    i64 p90_hazard = 0;
};
Stats compute_stats(const std::vector<Body> &bodies);
std::string render_report(const Registry &registry);

}  // namespace engine

#endif
