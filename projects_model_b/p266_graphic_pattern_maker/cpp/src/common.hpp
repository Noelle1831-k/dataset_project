#pragma once
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 HIGH_SCORE = 3600;
constexpr i64 LOW_OPACITY = 1000;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError : std::runtime_error {
    std::string code;
    explicit CliError(const std::string &text) : std::runtime_error(text), code(text) {}
};
[[noreturn]] void fail(const std::string &code);

struct Fields {
    std::map<std::string, std::string> values;
};
struct TokenLine {
    std::string command;
    std::vector<std::string> tokens;
};
struct Pattern {
    std::string pid;
    std::string motif;
    i64 scale = 0;
    i64 rotation = 0;
    i64 opacity = 0;
    std::string blend;
    i64 tiles = 0;
    i64 rev = 1;
    i64 score = 0;
};
struct Selection {
    std::vector<Pattern> matches;
    std::size_t limit = 0;
};
struct Snapshot {
    std::map<std::string, Pattern> items;
};

i64 pattern_score(i64 scale, i64 rotation, i64 opacity, i64 tiles);
std::string alert_label(i64 score, i64 opacity);
Status validate_pattern(const Pattern &pattern);
Pattern build_pattern(const Fields &fields);
Pattern revise_pattern(const Pattern &current, const std::string &motif, i64 scale,
                       i64 rotation, i64 opacity, const std::string &blend, i64 tiles);

TokenLine lex_line(const std::string &line);
Fields parse_fields(const std::vector<std::string> &tokens);
bool has_field(const Fields &fields, const std::string &key);
std::string require_field(const Fields &fields, const std::string &key);
void reject_unknown(const Fields &fields, std::initializer_list<const char *> allowed);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_id(const std::string &text);
std::string decode_choice(const std::string &text, std::initializer_list<const char *> choices);

class Registry {
public:
    bool has(const std::string &pid) const;
    const Pattern *get(const std::string &pid) const;
    void add(const Pattern &pattern);
    void remove(const std::string &pid);
    void replace(const Pattern &pattern);
    std::vector<Pattern> all() const;
    std::size_t size() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
private:
    std::unordered_map<std::string, Pattern> items_;
};

class JournalLog {
public:
    void capture(const Registry &registry);
    bool rollback(Registry &registry, std::size_t steps);
    std::size_t remaining() const;
private:
    std::vector<Snapshot> history_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> define(const Fields &fields) const;
    std::vector<std::string> update(const Fields &fields) const;
    std::vector<std::string> remove(const Fields &fields) const;
    std::vector<std::string> rollback(const Fields &fields) const;
private:
    Registry &registry_;
    JournalLog &journal_;
};

Selection select_patterns(const Registry &registry, const Fields &fields);
std::vector<Pattern> leaderboard(const Registry &registry, const Fields &fields);
std::vector<std::string> report_lines(const std::vector<Pattern> &patterns);
std::string render_item(const Pattern &pattern);
} // namespace engine
