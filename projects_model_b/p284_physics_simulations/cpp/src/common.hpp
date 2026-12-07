#pragma once

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, Syntax, BadArg, NotFound, Empty, DupId, Capacity, Range, Unknown };
constexpr i64 MAX_BODIES = 256;
constexpr i64 HISTORY_LIMIT = 64;
constexpr i64 SAFE_V = 1000000;
constexpr i64 SAFE_X = 1000000000000LL;

struct ProtocolError {
    Status status;
    std::string detail;
};

[[noreturn]] inline void fail(Status status, const std::string &detail) {
    throw ProtocolError{status, detail};
}

inline const char *status_name(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "JOURNAL_EMPTY";
    case Status::DupId: return "DUP_ID";
    case Status::Capacity: return "CAPACITY";
    case Status::Range: return "RANGE";
    case Status::Unknown: return "UNKNOWN_CMD";
    default: return "ARG";
    }
}

struct Body {
    std::string ident;
    i64 mass = 0;
    i64 x = 0;
    i64 v = 0;
    i64 q = 0;
    i64 energy() const;
};

struct FieldBounds {
    i64 low;
    i64 high;
};

FieldBounds bounds_for(const std::string &name);
std::vector<std::string> body_fields();
std::vector<std::string> tokenize(const std::string &line);
i64 parse_integer(const std::string &raw, i64 low, i64 high);
std::string parse_identifier(const std::string &raw);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens);
void select_keys(const std::map<std::string, std::string> &pairs,
                 const std::vector<std::string> &allowed,
                 const std::vector<std::string> &required);
i64 read_scalar(const std::map<std::string, std::string> &pairs,
                const std::string &key, i64 low, i64 high,
                std::optional<i64> fallback = std::nullopt);
std::string read_literal(const std::map<std::string, std::string> &pairs,
                         const std::string &key, const std::vector<std::string> &choices,
                         std::optional<std::string> fallback = std::nullopt);

Body make_body(const std::string &ident, i64 mass, i64 x, i64 v, i64 q);
Body update_body(const Body &body, const std::map<std::string, i64> &changes);
void check_evolved(i64 x, i64 v);

struct Totals {
    i64 mass = 0;
    i64 momentum = 0;
    i64 energy = 0;
};

class Registry {
public:
    void ensure_new(const std::string &ident) const;
    void add(const Body &body);
    const Body &get(const std::string &ident) const;
    void replace(const Body &body);
    Body remove(const std::string &ident);
    const std::vector<Body> &all() const;
    std::vector<Body> snapshot() const;
    void restore(const std::vector<Body> &bodies);
    i64 count() const;
    Totals aggregate() const;
private:
    std::vector<Body> bodies_;
};

struct Meta {
    i64 steps = 0;
    i64 time = 0;
};

struct JournalEntry {
    std::vector<Body> bodies;
    Meta meta;
};

class Journal {
public:
    void record(const std::vector<Body> &bodies, const Meta &meta);
    JournalEntry rewind(i64 count);
    i64 size() const;
private:
    std::deque<JournalEntry> entries_;
};

class Engine {
public:
    Body register_body(const Body &body);
    Body update(const std::string &ident, const std::map<std::string, i64> &changes);
    Body remove(const std::string &ident);
    i64 step(i64 ticks, i64 gravity);
    i64 rollback(i64 count);
    i64 history_size() const;
    Registry registry;
    Journal journal;
    i64 steps = 0;
    i64 time = 0;
private:
    void record();
};

struct FilterSpec {
    std::map<std::string, i64> bounds;
};

struct Ranked {
    i64 matched = 0;
    std::vector<Body> visible;
};

bool passes(const Body &body, const FilterSpec &spec);
i64 criterion(const Body &body, const std::string &sort_key);
Ranked select_bodies(const std::vector<Body> &bodies, const FilterSpec &spec,
                     const std::string &sort_key, bool descending, i64 limit);

struct Stats {
    i64 bodies = 0;
    i64 steps = 0;
    i64 time = 0;
    i64 mass = 0;
    i64 momentum = 0;
    i64 energy = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

Stats evaluate(const std::vector<Body> &bodies, i64 steps, i64 time);
std::string render_body(const std::string &label, const Body &body);
std::string render_report(const Stats &stats);

} // namespace engine
