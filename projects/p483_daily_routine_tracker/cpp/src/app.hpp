#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Routine {
    std::string rid;
    std::string name;
    int duration;
    int priority;
    int energy;
    int ok;
    int skip;
    int streak;
    int total_min;
    Routine();
    Routine(const std::string &id, const std::string &label, int dur, int pri, int eng);
    int score() const;
};

using Snapshot = std::map<std::string, Routine>;

class Store {
public:
    std::map<std::string, Routine> items;
    std::vector<std::string> order;
    bool dirty;
    Store();
    void touch();
    std::vector<std::string> ids();
    bool has(const std::string &rid) const;
    Routine &get(const std::string &raw_id);
    void insert(const Routine &item);
    void remove(const std::string &rid);
    int size() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &saved);
    std::vector<Routine> sortedById();
};

class History {
public:
    std::vector<std::pair<std::string, Snapshot> > frames;
    std::size_t limit;
    History();
    bool empty() const;
    void dropOldest();
    void record(const std::string &label, Store &store);
    bool undo(Store &store, std::string &label);
};

struct AppError {
    std::string code;
    explicit AppError(const std::string &value);
};

std::vector<std::string> tokenize(const std::string &line);
void need_args(const std::vector<std::string> &argv, std::size_t count);
int parse_int(const std::string &raw, int low, int high);
std::string parse_id(const std::string &raw);
std::string parse_name(const std::string &raw);
bool parse_status(const std::string &raw);

std::string cmd_add(Store &store, History &history, const std::vector<std::string> &argv);
std::string cmd_update(Store &store, History &history, const std::vector<std::string> &argv);
std::string cmd_delete(Store &store, History &history, const std::vector<std::string> &argv);
std::string cmd_log(Store &store, History &history, const std::vector<std::string> &argv);
std::string cmd_undo(Store &store, History &history);

std::vector<std::string> list_lines(Store &store);
std::string cmd_search(Store &store, const std::vector<std::string> &argv);

std::vector<Routine> ranked(Store &store);
std::string cmd_top(Store &store, const std::vector<std::string> &argv);
std::string cmd_plan(Store &store, const std::vector<std::string> &argv);

struct Totals {
    int count;
    int total_min;
    int mean;
    int ok;
    int skip;
    int best_streak;
    std::string best_id;
};

Totals aggregate(Store &store);
std::string cmd_stats(Store &store);

#endif
