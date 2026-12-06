#pragma once
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Point {
    long long ts;
    long long value;
};

struct Series {
    std::string id;
    int window;
    long long threshold_bp;
    std::vector<Point> points;
};

struct Anomaly {
    std::string aid;
    std::string sid;
    long long ts;
    long long value;
    long long score;
    bool acked;
};

struct Snapshot {
    std::map<std::string, Series> series;
    std::vector<Anomaly> anomalies;
    long long next_anomaly;
};

struct State {
    std::map<std::string, Series> series;
    std::vector<Anomaly> anomalies;
    std::vector<Snapshot> snapshots;
    long long next_anomaly = 1;
};

long long parse_int(const std::string &text, bool *ok);
bool valid_id(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool parse_bounds(const std::vector<std::string> &parts, std::size_t index,
                  long long *low, long long *high);
Point *find_point(std::vector<Point> &points, long long timestamp, int *index);
bool insert_point(std::vector<Point> &points, Point point);
Anomaly *find_anomaly(State &state, const std::string &aid);
Anomaly *find_anomaly_at(State &state, const std::string &sid, long long ts);
long long trunc_div(long long num, long long den);
void snapshot(State &state);
std::string undo(State &state);
std::string create_series(State &state, const std::vector<std::string> &parts);
std::string delete_series(State &state, const std::vector<std::string> &parts);
std::string observe(State &state, const std::vector<std::string> &parts);
std::string analyze(State &state, const std::vector<std::string> &parts);
std::string acknowledge(State &state, const std::vector<std::string> &parts);
std::string query_range(State &state, Series &series, long long low, long long high);
std::string range_summary(const std::vector<Point> &points, long long *count,
                          long long *low, long long *high, long long *mean);
std::string global_stats(State &state);
std::string rank_series(State &state, const std::vector<std::string> &parts);
