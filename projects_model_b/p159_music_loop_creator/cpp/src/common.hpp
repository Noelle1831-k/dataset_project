#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Parsed {
    bool ok = false;
    std::string command;
    std::map<std::string, std::string> values;
    std::string error;
};

struct Loop {
    std::string id;
    std::string instrument;
    int tempo = 0;
    int steps = 0;
    std::vector<int> notes;
    std::vector<int> vels;
};

struct Context {
    std::vector<Loop> loops;
    std::vector<std::vector<Loop>> history;
};

struct Outcome {
    bool ok = false;
    std::string error;
    std::string text;
};

Parsed lex_parse(const std::string &line);
std::string lex_integer(const std::string &raw, i64 low, i64 high, i64 &out);
bool lex_check(const std::map<std::string, std::string> &values,
               const std::vector<std::string> &required,
               const std::vector<std::string> &optional, std::string &error);

bool dom_instrument(const std::string &raw, std::string &canonical);
bool dom_valid_tempo(i64 tempo);
bool dom_valid_steps(i64 steps);
std::string dom_build(const std::string &id, const std::string &instrument,
                      i64 tempo, i64 steps, Loop &out);
i64 dom_hits(const Loop &loop);
i64 dom_density(const Loop &loop);
i64 dom_energy(const Loop &loop);
void dom_resize(Loop &loop, int tempo, int steps);

Loop *reg_find(Context &context, const std::string &id);
const Loop *reg_find(const Context &context, const std::string &id);
bool reg_add(Context &context, const Loop &loop);
std::vector<const Loop *> reg_all(const Context &context);
std::vector<Loop> reg_snapshot(const Context &context);
void reg_restore(Context &context, const std::vector<Loop> &snapshot);

Outcome ops_define(Context &context, const std::string &id,
                   const std::string &instrument, i64 tempo, i64 steps);
Outcome ops_place(Context &context, const std::string &id, i64 step,
                  i64 note, i64 vel);
Outcome ops_clear(Context &context, const std::string &id, i64 step);
Outcome ops_update(Context &context, const std::string &id, bool has_tempo,
                   i64 tempo, bool has_steps, i64 steps);

void jrn_record(Context &context);
Outcome jrn_rollback(Context &context, i64 count);

std::vector<const Loop *> srch_select(const Context &context,
                                      const std::string &instrument,
                                      i64 tempo_min, i64 tempo_max,
                                      const std::string &mode, i64 top);
std::vector<std::string> met_filter(const std::vector<const Loop *> &loops);
std::vector<std::string> met_detail(const Loop &loop);
std::vector<std::string> met_aggregate(const Context &context);
std::string met_join(const std::vector<std::string> &lines);
}  // namespace engine
#endif
