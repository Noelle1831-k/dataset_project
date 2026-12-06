#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_TRIPS = 64;
const int TODAY = 1000;
const long long FLAG_BUDGET = 200000;
const int FLAG_SCORE = 50;
const int FLAG_HORIZON = 14;
const int MAX_DAY = 3650;
const long long MAX_BUDGET = 10000000;
const int MAX_SCORE = 100;
const int ID_MAX = 16;
const int DEST_MAX = 16;
const int ACT_MAX = 12;
const int MAX_ACTS = 8;

struct Trip {
    std::string id;
    std::string dest;
    int start;
    int end;
    long long budget;
    int score;
    std::vector<std::string> acts;
};

struct Snapshot {
    std::string label;
    std::vector<Trip> trips;
};

struct Store {
    std::vector<Trip> trips;
    std::vector<Snapshot> stack;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool valid_token(const std::string &text, int limit);
bool parse_int(const std::string &text, long long &out);
bool parse_bounded(const std::string &text, long long low, long long high, long long &out);
std::vector<std::string> parse_activities(const std::string &text, bool &ok);

// store.cpp
void store_init(Store &store);
int find_index(const Store &store, const std::string &tid);
Trip *get_trip(Store &store, const std::string &tid);
void clone_trip(const Trip &src, Trip &dst);
bool add_trip(Store &store, const Trip &trip);
bool remove_at(Store &store, int idx);
std::string status_of(const Trip &trip);
int duration_of(const Trip &trip);
bool is_flagged(const Trip &trip);

// mutations.cpp
std::string mut_add(Store &store, const std::vector<std::string> &args);
std::string mut_upd(Store &store, const std::vector<std::string> &args);
std::string mut_del(Store &store, const std::vector<std::string> &args);

// history.cpp
bool hist_push(Store &store, const std::string &label);
std::string hist_undo(Store &store, int steps);

// query.cpp
bool normalize_mode(const std::string &text, std::string &mode);
bool matches(const Trip &trip, const std::string &mode);
std::vector<const Trip *> select_trips(const Store &store, const std::string &mode);
std::string format_trip(const Trip &trip);
std::vector<std::string> render_list(Store &store, const std::string &mode);

// ranking.cpp
bool rank_less(const Trip *left, const Trip *right);
std::vector<const Trip *> select_top(Store &store, int k);
std::vector<std::string> render_top(Store &store, int k);

// analytics.cpp
long long median_of(const std::vector<long long> &values);
int outlier_count(const Store &store, long long median);
std::string favorite_activity(const Store &store, long long &count);
std::vector<std::string> build_stats(const Store &store);

#endif
