#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <utility>
#include <map>
#include <string>
#include <vector>

using std::map;
using std::string;
using std::vector;

struct Leg {
    string id;
    string name;
    string mode;
    int start;
    int end;
    int dist;
    int cost;
    long long seq;
};

struct HistoryEntry {
    string kind;
    string id;
    string field;
    Leg snapshot;
};

struct Store {
    map<string, Leg> routes;
    long long sequence;
    vector<HistoryEntry> history;
    Store() : sequence(0) {}
};

struct AppError {
    string code;
    explicit AppError(const string &text) : code(text) {}
};

const int ID_LIMIT = 16;
const int NAME_LIMIT = 24;
const int START_MAX = 1440;
const int DIST_MAX = 100000;
const int COST_MAX = 1000000;
const int K_MAX = 200;
const int MAX_ROUTES = 200;
const int HISTORY_MAX = 512;

// parser.cpp
vector<string> tokenize(const string &line);
int parse_int(const string &token, int lo, int hi);
string parse_id(const string &token);
string parse_name(const string &token);
string parse_mode(const string &token);
string parse_field(const string &token);
string parse_key(const string &token);
int parse_optional_int(const string &token, int lo, int hi, bool &wild);
void require_args(const vector<string> &args, std::size_t count);

// store.cpp
int store_count(const Store &st);
bool store_has(const Store &st, const string &rid);
Leg *store_get(Store &st, const string &rid);
Leg &store_need(Store &st, const string &rid);
vector<string> store_ids(const Store &st);
void store_insert(Store &st, const Leg &leg);
Leg store_remove(Store &st, const string &rid);
void store_record(Store &st, const HistoryEntry &entry);

// mutations.cpp
vector<string> add_leg(Store &st, const string &rid, const string &name,
                       const string &mode, int start, int end, int dist,
                       int cost);
vector<string> update_leg(Store &st, const string &rid, const string &field,
                          const string &token);
vector<string> delete_leg(Store &st, const string &rid);

// history.cpp
vector<string> undo_last(Store &st);

// query.cpp
vector<string> get_route(Store &st, const string &rid);
vector<string> list_routes(Store &st, const string &mode, bool filter_mode,
                           int max_cost, bool filter_cost);

// ranking.cpp
long long metric_of(const Leg &leg, const string &key);
vector<string> rank_routes(Store &st, int k, const string &key);
vector<string> plan_trip(Store &st, int win_start, int win_end);

// analytics.cpp
int duration_of(const Leg &leg);
long long speed_index(const Leg &leg);
long long value_of(const Leg &leg);
vector<string> stats(Store &st);

// main.cpp
vector<string> dispatch(Store &st, const string &cmd, const vector<string> &args);

#endif
