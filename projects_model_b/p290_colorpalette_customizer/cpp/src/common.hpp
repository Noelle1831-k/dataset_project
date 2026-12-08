#ifndef PALETTE_COMMON_HPP
#define PALETTE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <istream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
};

struct Token {
    std::string key;
    std::string value;
};

struct Lexed {
    std::string command;
    std::vector<Token> tokens;
};

struct Color {
    std::string ident;
    int hue;
    int sat;
    int light;
    int contrast;
};

struct Registry {
    std::map<std::string, Color> items;
};

struct Journal {
    std::vector<std::map<std::string, Color>> snapshots;
};

struct Engine {
    Registry registry;
    Journal journal;
};

struct Metrics {
    int count;
    int mean_sat;
    int median_light;
    int p90_vibrancy;
    int mean_contrast;
    int hue_span;
};

Lexed lex_line(const std::string &line);
i64 lex_int(const std::string &text);
i64 lex_range(const std::string &text, i64 low, i64 high);
std::map<std::string, std::string> lex_args(
    const std::vector<Token> &tokens, const std::vector<std::string> &allowed);
void lex_require(const std::map<std::string, std::string> &args,
                 const std::vector<std::string> &keys);

bool dom_valid_id(const std::string &text);
std::string dom_checked_id(const std::string &text);
int dom_clamp(int value, int low = 0, int high = 100);
Color dom_make_color(const std::string &ident, int hue, int sat, int light,
                     int contrast = 50);
Color dom_adjust_color(const Color &color, int hue_delta = 0, int sat_delta = 0,
                       int light_delta = 0, int contrast_delta = 0);
int dom_vibrancy(const Color &color);
void dom_validate_metric(const std::string &metric);
int dom_metric_value(const Color &color, const std::string &metric);

int reg_count(const Registry &reg);
bool reg_has(const Registry &reg, const std::string &ident);
void reg_add(Registry &reg, const Color &color);
Color reg_get(const Registry &reg, const std::string &ident);
void reg_update(Registry &reg, const Color &color);
Color reg_remove(Registry &reg, const std::string &ident);
std::vector<Color> reg_values(const Registry &reg);
std::map<std::string, Color> reg_snapshot(const Registry &reg);
void reg_restore(Registry &reg, const std::map<std::string, Color> &state);

int jrn_depth(const Journal &journal);
void jrn_record(Journal &journal, const std::map<std::string, Color> &state);
int jrn_rollback(Journal &journal, Registry &reg, int steps);

std::string ops_register(Engine &engine, const std::vector<Token> &tokens);
std::string ops_adjust(Engine &engine, const std::vector<Token> &tokens);
std::string ops_remove(Engine &engine, const std::vector<Token> &tokens);
std::string ops_rollback(Engine &engine, const std::vector<Token> &tokens);

std::string srch_filter(const std::vector<Color> &colors, const std::vector<Token> &tokens);
std::string srch_leaderboard(const std::vector<Color> &colors, const std::vector<Token> &tokens);

std::string met_render_ids(const std::vector<std::string> &identifiers);
int met_percentile_index(int size, int percent);
Metrics met_rollup(const std::vector<Color> &colors);
std::string met_report(const std::vector<Color> &colors);

bool run_session(std::istream &stream);
}  // namespace engine

#endif
