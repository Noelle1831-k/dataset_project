#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <vector>

const long long MIN_DIST = 1;
const long long MAX_DIST = 100000;
const long long MIN_DUR = 1;
const long long MAX_DUR = 100000;
const long long MIN_COST = 0;
const long long MAX_COST = 1000000;
const int HISTORY_CAP = 32;

struct Route {
    std::string rid;
    std::string mode;
    std::string src;
    std::string dst;
    long long dist;
    long long dur;
    long long cost;
    int seq;

    Route();
    Route(const std::string &id, const std::string &m, const std::string &s,
          const std::string &d, long long km, long long minutes, long long cents,
          int stamp);
    Route clone() const;
    void apply_metrics(long long km, long long minutes, long long cents);
    long long pace_score() const;
};

struct Record {
    std::string kind;
    std::string rid;
    Route saved;
    bool has_route;
    long long prev_dist;
    long long prev_dur;
    long long prev_cost;
    Record();
};

class History {
public:
    std::deque<Record> entries;
    void push(const Record &record);
    bool pop(Record &out);
    std::size_t size() const;
    std::string describe() const;
};

using AdjTable = std::map<std::string, std::vector<Route>>;

struct Store {
    std::map<std::string, Route> routes;
    int stamp;
    History history;
    int graph_rev;
    bool graph_valid;
    AdjTable graph;

    Store();
    int next_stamp();
    int count() const;
    bool has(const std::string &rid) const;
    Route *get(const std::string &rid);
    const Route *get(const std::string &rid) const;
    void put(const Route &route);
    bool drop(const std::string &rid);
    void invalidate();
};

// parser module
bool is_space_char(char ch);
std::vector<std::string> split_line(const std::string &line);
bool is_ascii_alnum(char ch);
bool is_code(const std::string &token);
bool is_ident(const std::string &token);
bool parse_int(const std::string &token, long long &value);
int parse_bounded(const std::string &token, long long low, long long high,
                  long long &value);
std::string upper_copy(const std::string &token);
std::string parse_mode(const std::string &token);

// history module
std::string replay(Store &state, const Record &record);
std::string undo(Store &state);

// query module
std::vector<Route> by_mode(const Store &state, const std::string &mode);
std::vector<Route> by_duration(const Store &state, long long max_min);
AdjTable &adjacency(Store &state);
std::string plan_trip(Store &state, const std::string &src,
                      const std::string &dst, long long max_min,
                      long long budget);

// ranking module
std::string rank_command(Store &state, const std::string &mode, long long limit);
std::string format_ranking(const std::vector<Route> &picked);

// analytics module
struct Stats {
    long long count;
    long long total_dist;
    long long total_dur;
    long long total_cost;
    long long mean_cost;
    long long median_cost;
    long long outliers;

    Stats();
};

Stats compute_stats(const std::vector<Route> &routes);
std::string format_stats(const std::string &mode, const Stats &result);
std::string stats_command(Store &state, const std::string &mode);

// mutations module
std::string add_route(Store &state, const std::vector<std::string> &args);
std::string update_route(Store &state, const std::vector<std::string> &args);
std::string delete_route(Store &state, const std::vector<std::string> &args);

#endif
