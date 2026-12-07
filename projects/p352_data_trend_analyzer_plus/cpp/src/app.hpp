#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

const int MAX_SERIES = 100;
const int MAX_POINTS = 2000;
const int HISTORY_LIMIT = 200;

struct Point {
    int x;
    long long y;
};

struct Series {
    std::string id;
    std::string label;
    std::map<int, long long> points;
};

struct Store {
    std::map<std::string, Series> series;
};

struct Command {
    std::string cmd;
    std::string id;
    std::string label;
    long long y;
    int x;
    int lo;
    int hi;
    int k;
    int steps;
    Command() : y(0), x(0), lo(0), hi(0), k(0), steps(0) {}
};

struct ParseResult {
    bool blank;
    bool ok;
    std::string error;
    Command command;
    ParseResult() : blank(false), ok(true) {}
};

struct HistoryEntry {
    std::string operation;
    Store snapshot;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Stats {
    long long n;
    long long sum;
    long long min;
    long long max;
    long long mean;
    long long median;
    long long mad;
};

struct Trend {
    long long n;
    long long slope;
    std::string direction;
};

struct RankRow {
    std::string id;
    long long slope;
};

std::string trim_text(const std::string &text);
ParseResult parse_line(const std::string &line);

Store empty_store();
bool create_series(Store &store, const std::string &id, const std::string &label);
Series *get_series(Store &store, const std::string &id);
const Series *get_series(const Store &store, const std::string &id);
std::string put_point(Store &store, const std::string &id, int x, long long y);
std::string drop_point(Store &store, const std::string &id, int x);
std::vector<Point> sorted_points(const Series &series);
std::size_t series_count(const Series &series);
std::vector<const Series *> list_series(const Store &store);
Store clone_store(const Store &store);

void history_record(History &history, const Store &store, const std::string &operation);
bool history_undo(History &history, Store &store, std::string &operation);

std::string apply_create(Store &store, History &history, const std::string &id, const std::string &label);
std::string apply_add(Store &store, History &history, const std::string &id, int x, long long y);
std::string apply_del(Store &store, History &history, const std::string &id, int x);

std::vector<Point> select_range(const Series &series, int low, int high);
bool query_range(const Store &store, const std::string &id, int low, int high, std::vector<Point> &rows);
std::vector<const Series *> query_list(const Store &store);

long long div_trunc(long long numerator, long long denominator);
bool compute_stats(const Series &series, Stats &result);
bool compute_trend(const Series &series, Trend &result);
bool forecast(const Series &series, int steps, std::vector<Point> &rows);

std::vector<RankRow> rank_series(const Store &store, int limit);

#endif
