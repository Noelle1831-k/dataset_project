#ifndef FARM_ENGINE_COMMON_HPP
#define FARM_ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::map;
using std::string;
using std::vector;

constexpr int MAX_PLOTS = 6;
constexpr int MAX_PENS = 6;
constexpr int MAX_TOKENS = 12;
constexpr int MAX_KEY = 24;
constexpr int MAX_RAW = 24;
constexpr i64 FEED_UNIT_COST = 5;
constexpr int MAX_DEPTH = 96;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    string code;
};

struct Plot {
    int id = 0;
    string crop;
    i64 progress = 0;
};

struct Pen {
    int id = 0;
    string animal;
    i64 feed = 0;
    i64 produced = 0;
    i64 starved = 0;
};

struct Registry {
    i64 tick = 0;
    i64 cash = 0;
    int plotCount = 0;
    int penCount = 0;
    vector<Plot> plots;
    vector<Pen> pens;
    map<string, i64> inventory;
};

struct Snapshot {
    i64 tick = 0;
    i64 cash = 0;
    int plotCount = 0;
    int penCount = 0;
    vector<Plot> plots;
    vector<Pen> pens;
    map<string, i64> inventory;
};

struct Journal {
    std::deque<Snapshot> snaps;
    string note;
};

struct Engine {
    Registry *reg = nullptr;
    Journal *log = nullptr;
    bool active = false;
};

struct CropSpec {
    const char *name;
    i64 cost;
    i64 need;
    i64 base;
    i64 harvest;
};

struct AnimalSpec {
    const char *name;
    i64 cost;
    i64 consume;
    i64 base;
    i64 yield;
    const char *product;
};

bool lex_split(const string &line, string &command, vector<string> &tokens);
void lex_pairs(const vector<string> &tokens, map<string, string> &pairs);
const string *lex_find(const map<string, string> &pairs, const string &key);
i64 lex_int(const map<string, string> &pairs, const string &key, i64 low, i64 high);
i64 lex_optional(const map<string, string> &pairs, const string &key, i64 fallback, i64 low, i64 high);
string lex_word(const map<string, string> &pairs, const string &key,
                const vector<string> &allowed, const char *unknownCode);

const CropSpec *dom_crop(const string &name);
const AnimalSpec *dom_animal(const string &name);
const vector<string> &dom_cropNames();
const vector<string> &dom_animalNames();
bool dom_isItem(const string &name);
i64 dom_itemBase(const string &name);
const char *dom_season(i64 tick);
i64 dom_seasonBps(i64 tick);
const char *dom_weather(i64 tick);
i64 dom_weatherBps(i64 tick);
i64 dom_weatherStep(i64 tick);
i64 dom_price(const string &item, i64 tick);

void reg_reset(Registry &reg, i64 cash, int plots, int pens);
Status reg_plot(Registry &reg, int id, Plot *&out);
Status reg_pen(Registry &reg, int id, Pen *&out);
void reg_add(Registry &reg, const string &item, i64 qty);
bool reg_take(Registry &reg, const string &item, i64 qty);
i64 reg_stock(const Registry &reg, const string &item);
int reg_planted(const Registry &reg);
int reg_stocked(const Registry &reg);
i64 reg_producedTotal(const Registry &reg);
i64 reg_starvedTotal(const Registry &reg);
i64 reg_inventoryValue(const Registry &reg);
Snapshot reg_snapshot(const Registry &reg);
void reg_restore(Registry &reg, const Snapshot &snap);

void jrn_reset(Journal &log, const Registry &reg);
int jrn_push(Journal &log, const Registry &reg);
int jrn_depth(const Journal &log);
int jrn_rollback(Journal &log, Registry &reg, i64 steps);

vector<string> ops_init(Engine &eng, const map<string, string> &pairs);
vector<string> ops_plant(Engine &eng, const map<string, string> &pairs);
vector<string> ops_raise(Engine &eng, const map<string, string> &pairs);
vector<string> ops_tend(Engine &eng, const map<string, string> &pairs);
vector<string> ops_advance(Engine &eng, const map<string, string> &pairs);
vector<string> ops_sell(Engine &eng, const map<string, string> &pairs);

vector<string> srch_filter(Registry &reg, const map<string, string> &pairs);

i64 met_mean(const vector<i64> &values);
i64 met_median(const vector<i64> &values);
string met_top(const Registry &reg);
vector<string> met_report(Registry &reg);

vector<string> route(Engine &eng, const string &command, const map<string, string> &pairs);
int runSession(std::istream &in, std::ostream &out);

}  // namespace engine

#endif
