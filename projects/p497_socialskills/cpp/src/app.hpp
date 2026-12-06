#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

constexpr int SKILL_COUNT = 3;
constexpr int BASE_SCORE = 200;
constexpr int SCORE_MIN = 0;
constexpr int SCORE_MAX = 1000;
constexpr int SCORE_READY = 400;
constexpr int HISTORY_LIMIT = 400;
constexpr int ID_MAX_LEN = 16;
constexpr int LABEL_MAX_LEN = 20;

extern const char *SKILLS_NAMES[SKILL_COUNT];

struct User {
    string uid;
    string name;
    int scores[SKILL_COUNT];
    int goals[SKILL_COUNT];
    long long xp;
    long long minutes;
    User();
    User(const string &id, const string &nm);
    User clone() const;
    int total_score() const;
};

struct Store {
    map<string, User> users;
    int count() const;
    User *find(const string &uid);
    bool insert(const User &user);
    bool drop(const string &uid);
    void restore(const string &uid, bool present, const User &user);
};

struct Snapshot {
    string uid;
    bool present;
    User user;
    Snapshot();
    Snapshot(const string &id, bool has, const User &value);
};

struct History {
    vector<Snapshot> records;
    size_t limit;
    History();
    void record(const string &uid, bool present, const User &user);
    int undo(Store &store, int count);
    size_t depth() const;
};

/* parser.cpp */
vector<string> tokenize(const string &line);
bool is_uid(const string &tok);
bool is_name(const string &tok);
int skill_index(const string &tok);
bool parse_int(const string &tok, long long &out);
bool in_range(long long value, long long low, long long high);

/* mutations.cpp */
int clamp_score(int value);
string create_user(Store &store, History &history, const string &uid, const string &name);
string apply_score(Store &store, History &history, const string &uid, int skill, long long delta, int &out);
string apply_log(Store &store, History &history, const string &uid, int skill, long long minutes, int &out);
string set_goal(Store &store, History &history, const string &uid, int skill, long long target);
string delete_user(Store &store, History &history, const string &uid, string &out_name);
bool goal_ready(const User &user, int skill);
int ready_count(const User &user);
bool is_active(const User &user, int skill);

/* query.cpp */
vector<User> sorted_users(const Store &store);
vector<User> filter_min(const Store &store, int skill, int minimum);
int count_at_least(const Store &store, int skill, int minimum);
int active_count(const Store &store, int skill);
vector<User> lookup_prefix(const Store &store, const string &prefix);

/* ranking.cpp */
bool comes_before(const User &left, const User &right, int skill);
vector<User> order_users(const Store &store, int skill);
vector<User> top_users(const Store &store, int skill, int limit);
string format_rank(int rank, const User &user, int skill);

/* analytics.cpp */
long long mean_of(const vector<int> &values, int count);
pair<long long, long long> stat_totals(const Store &store);
pair<string, long long> leader_of(const Store &store);
pair<int, int> goal_totals(const Store &store);
vector<string> stats_report(const Store &store, int history_depth);

#endif
