#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

constexpr int MAX_STAT = 200;
constexpr int MAX_CREDITS = 1000000;
constexpr int MAX_FUEL = 1000000;
constexpr int HISTORY_LIMIT = 32;

struct Plane {
    std::string pid;
    std::string cls;
    int atk;
    int defense;
    int speed;
    int cost;
    int missions;
    int kills;
    int damage;

    Plane();
    Plane(const std::string &id, const std::string &kind, int a, int d, int s, int c);
    int power() const;
    int field_value(const std::string &name) const;
    void set_field(const std::string &name, int value);
};

struct Snapshot {
    std::string name;
    int credits;
    int fuel;
    int turn;
    std::vector<Plane> planes;

    Snapshot();
};

struct Squadron {
    std::string name;
    int credits;
    int fuel;
    int turn;
    bool active;
    std::vector<Plane> planes;

    Squadron();
    void reset(const std::string &fresh_name, int fresh_credits, int fresh_fuel);
    Plane *find(const std::string &pid);
    void insert(const Plane &plane);
    int count() const;
    int total_power() const;
    std::vector<std::string> sorted_ids() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> stack;

    History();
    void clear();
    void push(const Squadron &sq);
    bool undo(Squadron &sq);
    int depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int low, int high, int &out);
bool parse_word(const std::string &text, int limit, std::string &out);
bool valid_class(const std::string &text);
bool valid_stat_field(const std::string &text);
bool valid_query_field(const std::string &text);
bool valid_op(const std::string &text);
bool apply_op(int left, const std::string &op, int right, bool &out);

void resolve_dogfight(const Plane &plane, int enemy_hp, int enemy_atk, int enemy_def, bool &win, int &rounds, int &damage);

std::string cmd_init(Squadron &sq, const std::vector<std::string> &args, History &hist);
std::string cmd_add(Squadron &sq, const std::vector<std::string> &args, History &hist);
std::string cmd_upgrade(Squadron &sq, const std::vector<std::string> &args, History &hist);
std::string cmd_mission(Squadron &sq, const std::vector<std::string> &args, History &hist);
std::string cmd_undo(Squadron &sq, History &hist);
std::string cmd_query(Squadron &sq, const std::vector<std::string> &args);
std::string cmd_rank(Squadron &sq, const std::vector<std::string> &args);
std::string cmd_stats(Squadron &sq);
std::string cmd_state(Squadron &sq);
std::string dispatch(Squadron &sq, History &hist, const std::vector<std::string> &args);

#endif
