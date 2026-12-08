#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
constexpr size_t MAX_ARTISTS = 128;
constexpr size_t MAX_SNAPSHOTS = 1024;
constexpr size_t MAX_ENTRIES = 4096;

enum class Status {
    Ok, BadArg, NotFound, Empty, Syntax, Command, State, Duplicate, Rollback, Limit
};

struct Artist {
    std::string id;
    std::string name;
    std::string genre;
    i64 fee;
    i64 draw;
    bool active;
};

struct Registry {
    bool initialized = false;
    i64 budget = 0;
    i64 capacity = 1;
    i64 weather = 50;
    i64 competition = 50;
    i64 day = 0;
    i64 total_revenue = 0;
    i64 total_cost = 0;
    i64 last_attendance = 0;
    i64 last_satisfaction = 50;
    std::vector<Artist> artists;
};

struct LogEntry {
    i64 seq;
    std::string action;
    std::string detail;
};

struct Journal {
    std::vector<Registry> snapshots;
    std::vector<LogEntry> entries;
};

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> args;
    bool has(const std::string &key) const;
    std::string get(const std::string &key) const;
};

const char *status_code(Status code);

void lex_parse(const std::string &text, ParsedLine &out);
i64 lex_int(const ParsedLine &line, const std::string &key, i64 low, i64 high);
void lex_require(const ParsedLine &line, const std::vector<std::string> &keys);
void lex_reject(const ParsedLine &line, const std::vector<std::string> &allowed);

std::string dom_parse_genre(const std::string &raw);
bool dom_parse_status(const std::string &raw, bool &active);
Artist dom_make_artist(const std::string &id, const std::string &name,
                       const std::string &genre, i64 fee, i64 draw);
i64 dom_score(const Artist &artist);
i64 dom_clamp(i64 value, i64 low, i64 high);

void reg_reset(Registry &reg, i64 budget, i64 capacity, i64 weather, i64 competition);
size_t reg_find_index(const Registry &reg, const std::string &id);
const Artist *reg_find(const Registry &reg, const std::string &id);
Artist *reg_find_mut(Registry &reg, const std::string &id);
void reg_add(Registry &reg, const Artist &artist);
bool reg_remove(Registry &reg, const std::string &id);
std::vector<size_t> reg_active_indices(const Registry &reg);
i64 reg_sum_active(const Registry &reg, bool use_fee);
int reg_genre_count(const Registry &reg);

void jrn_reset(Journal &journal);
void jrn_capture(Journal &journal, const Registry &reg);
void jrn_record(Journal &journal, const std::string &action, const std::string &detail);
void jrn_rollback(Journal &journal, Registry &reg, i64 steps);
void jrn_print_entries(const Journal &journal, i64 limit);

void ops_init(Registry &reg, Journal &journal, const ParsedLine &line);
void ops_book(Registry &reg, Journal &journal, const ParsedLine &line);
void ops_update(Registry &reg, Journal &journal, const ParsedLine &line);
void ops_remove(Registry &reg, Journal &journal, const ParsedLine &line);
void ops_run(Registry &reg, Journal &journal, const ParsedLine &line);
void ops_rollback(Registry &reg, Journal &journal, const ParsedLine &line);

void srch_print_lineup(const Registry &reg, const ParsedLine &line);
void srch_print_leaderboard(const Registry &reg, const ParsedLine &line);
void met_print_summary(const Registry &reg);

}  // namespace engine
