#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Snapshot {
    int sid;
    std::string name;
    int lane;
    int power;
    int games;
    int wins;
    int turns;
};

struct Strategy {
    int sid;
    std::string name;
    int lane;
    int power;
    int games;
    int wins;
    int turns;
    Strategy();
    Strategy(int sidValue, const std::string &nameValue, int laneValue, int powerValue);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct Store {
    int lanes;
    int capacity;
    std::map<int, Strategy> items;
    Store();
    void reset(int laneCount, int cap);
    int count() const;
    bool has(int sid) const;
    Strategy *get(int sid);
    void insert(const Strategy &strat);
    void remove(int sid);
    std::vector<Strategy> ordered() const;
    long total_power() const;
};

struct HistoryEntry {
    char kind;
    Snapshot snap;
};

struct History {
    std::vector<HistoryEntry> entries;
    void clear();
    int depth() const;
    void push(char kind, const Snapshot &snap);
    int undo(int steps, Store &store);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool in_range(int value, int low, int high);
bool valid_name(const std::string &tok);
std::string upper_command(const std::string &tok);

std::string add_strategy(Store &store, History &history, const std::vector<std::string> &argv);
std::string move_strategy(Store &store, History &history, const std::vector<std::string> &argv);
std::string delete_strategy(Store &store, History &history, const std::vector<std::string> &argv);

std::vector<std::string> run_query(Store &store, const std::vector<std::string> &argv);

int winrate_bp(const Strategy &strat);
int score_of(const Strategy &strat);
std::vector<Strategy> order_rows(const std::vector<Strategy> &rows);
int median_power(const std::vector<int> &values);
void spread(const std::vector<int> &values, int &high, int &low);

std::string format_eval(const Strategy &strat);
std::string format_state(const Strategy &strat);
std::string format_stats(const Store &store);

#endif
