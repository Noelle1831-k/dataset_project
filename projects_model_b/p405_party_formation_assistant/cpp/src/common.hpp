#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <climits>
#include <cmath>
#include <algorithm>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr int kMaxChars = 256;
constexpr int kMaxParties = 128;
constexpr int kMaxMembers = 5;
constexpr int kMaxJournal = 32;
constexpr int kMaxTopK = 128;
constexpr int kPowerMin = 0;
constexpr int kPowerMax = 1000;
constexpr int kTierMin = 1;
constexpr int kTierMax = 5;

struct Arg {
    std::string key;
    std::string value;
};

struct ParsedLine {
    std::string cmd;
    std::vector<Arg> args;
    std::string error;
};

struct Character {
    std::string cid;
    std::string role;
    i64 power = 0;
    i64 synergy = 0;
    i64 tier = 0;
    bool active = true;
};

struct Party {
    std::string pid;
    std::vector<std::string> members;
    bool active = true;
};

struct Entry {
    std::string pid;
    i64 score = 0;
    i64 avg_power = 0;
    i64 avg_sync = 0;
    i64 roles = 0;
    i64 harmony = 0;
    i64 members = 0;
};

struct Registry {
    std::vector<Character> chars;
    std::vector<Party> parties;
};

struct Snapshot {
    std::vector<Character> chars;
    std::vector<Party> parties;
};

struct Journal {
    std::deque<Snapshot> entries;
};

struct OpEngine {
    Registry *reg;
    Journal *journal;
};

struct Result {
    bool ok = false;
    Status status = Status::BadArg;
    std::string line;
};

struct Stats {
    i64 chars = 0;
    i64 parties = 0;
    i64 mean_power = 0;
    i64 median_power = 0;
    i64 mean_sync = 0;
    i64 top_score = 0;
    std::string top_pid = "NONE";
};

// lexer
void lex_split(const std::string &text, std::vector<std::string> &tokens);
bool lex_decode_int(const std::string &raw, i64 &out);
bool lex_valid_id(const std::string &raw);
bool lex_is_role(const std::string &role);
ParsedLine lex_parse_line(const std::string &text);
const Arg *lex_find_arg(const ParsedLine &line, const std::string &key);
bool lex_check_keys(const ParsedLine &line, std::initializer_list<const char *> allowed, std::string &extra);
bool lex_int_arg(const ParsedLine &line, const std::string &key, i64 &out);
bool lex_role_arg(const ParsedLine &line, std::string &role);

// domain
bool dom_stat_in_range(i64 value);
bool dom_tier_in_range(i64 value);
bool dom_build_character(const std::string &cid, const std::string &role, i64 power, i64 synergy, i64 tier, Character &out);
bool dom_build_party(const std::string &pid, const std::vector<std::string> &members, Party &out);

// registry
int reg_count_chars(const Registry &reg);
int reg_count_parties(const Registry &reg);
Character *reg_find_char(Registry &reg, const std::string &cid);
const Character *reg_find_char(const Registry &reg, const std::string &cid);
Party *reg_find_party(Registry &reg, const std::string &pid);
int reg_slot_for(const Registry &reg, const std::string &cid);
bool reg_add_char(Registry &reg, const Character &ch);
int reg_drop_char(Registry &reg, const std::string &cid);
bool reg_add_party(Registry &reg, const Party &party);
std::vector<Party> reg_active_parties(const Registry &reg);
Snapshot reg_snapshot(const Registry &reg);
void reg_restore(Registry &reg, const Snapshot &snap);

// journal
int jrn_depth(const Journal &journal);
bool jrn_record(Journal &journal, const Registry &reg);
int jrn_rollback(Journal &journal, Registry &reg, int steps);

// ops
Result ops_register(OpEngine &eng, const ParsedLine &line);
Result ops_update(OpEngine &eng, const ParsedLine &line);
Result ops_remove(OpEngine &eng, const ParsedLine &line);
Result ops_form(OpEngine &eng, const ParsedLine &line);
Entry ops_score(const Party &party, const std::vector<const Character *> &members);
std::string ops_alerts(const Entry &entry);
std::string ops_render_eval(const Entry &entry);

// search
std::vector<const Character *> srch_resolve_members(const Registry &reg, const Party &party);
std::vector<Entry> srch_party_entries(const Registry &reg);
void srch_sort_entries(std::vector<Entry> &entries);
std::vector<Entry> srch_leaderboard(const Registry &reg, i64 limit);
bool srch_top_entry(const Registry &reg, Entry &out);

// metrics
i64 met_mean(const std::vector<i64> &values);
i64 met_median(std::vector<i64> values);
Stats met_build_stats(const Registry &reg);
std::string met_render_stats(const Stats &stats);
std::string met_render_rank(int index, const Entry &entry);
}  // namespace engine

#endif
