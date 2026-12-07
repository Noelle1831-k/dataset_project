#ifndef TRAFFIC_COMMON_HPP
#define TRAFFIC_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct Segment {
    std::string sid;
    std::string corridor;
    i64 length_m = 0;
    i64 freeflow_kph = 0;
    i64 capacity_vph = 0;
    i64 volume_vph = 0;
    std::string status = "OPEN";
};

struct Forecast {
    i64 speed = 0;
    i64 travel = 0;
    i64 delay = 0;
    i64 demand = 0;
    std::string level;
    int alert = 0;
};

struct IntResult {
    bool ok = false;
    i64 value = 0;
    std::string error;
};

struct LexedLine {
    bool present = false;
    std::string command;
    std::vector<std::string> args;
};

struct Snapshot {
    std::vector<Segment> segments;
    i64 alerts = 0;
};

struct OpResult {
    bool ok = false;
    std::string code;
    std::string kind;
    std::string id;
    std::string corridor;
    std::string field;
    std::string value_text;
    Segment segment;
    Forecast forecast;
    i64 requested = 0;
    i64 restored = 0;
};

struct FilterRow {
    std::string id;
    i64 delay = 0;
};

struct RankRow {
    std::string id;
    i64 delay = 0;
    std::string level;
};

struct Board {
    std::vector<RankRow> rows;
    i64 total = 0;
};

struct ReportStats {
    i64 total = 0;
    i64 open = 0;
    i64 closed = 0;
    i64 alerts = 0;
    i64 mean_tenths = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 max_delay = 0;
    i64 congested = 0;
};

LexedLine lex_line(const std::string& line);
bool is_token(const std::string& text);
IntResult parse_int(const std::string& text);
IntResult parse_bounded(const std::string& text, i64 low, i64 high);
std::string parse_field(const std::string& text);
std::string parse_status(const std::string& text);

Segment make_segment(const std::string& sid, const std::string& corridor,
                     i64 length_m, i64 freeflow_kph,
                     i64 capacity_vph, i64 volume_vph);
Forecast predict(const Segment& segment, i64 hour);
std::string classify(i64 ratio_bps);

class Registry {
public:
    bool add(const Segment& segment);
    Segment* lookup(const std::string& sid);
    const Segment* lookup(const std::string& sid) const;
    bool remove(const std::string& sid);
    i64 count() const;
    i64 open_count() const;
    std::vector<Segment> segments() const;
    std::vector<Segment> open_segments() const;
    std::vector<Segment> in_corridor(const std::string& corridor) const;
    std::vector<Segment> snapshot() const;
    void restore(const std::vector<Segment>& rows);

private:
    std::unordered_map<std::string, Segment> items_;
};

class JournalLog {
public:
    void record(const Snapshot& snapshot);
    i64 depth() const;
    i64 rollback(i64 steps, Snapshot& target);
    void clear();

private:
    std::deque<Snapshot> frames_;
};

class OperationEngine {
public:
    OpResult register_segment(const std::vector<std::string>& args);
    OpResult update_segment(const std::vector<std::string>& args);
    OpResult forecast(const std::string& sid, i64 hour);
    OpResult rollback(i64 steps);

    Registry registry;
    JournalLog journal;
    i64 alerts = 0;

private:
    Snapshot snapshot() const;
};

std::vector<FilterRow> filter_corridor(const Registry& registry,
                                       const std::string& corridor,
                                       i64 hour, i64 max_delay);
Board leaderboard(const Registry& registry, i64 hour, i64 limit);

ReportStats evaluate_metrics(const Registry& registry, i64 hour, i64 alerts);
std::string format_filter(const std::string& corridor, i64 hour,
                          i64 max_delay, const std::vector<FilterRow>& rows);
std::vector<std::string> format_leaderboard(i64 hour, i64 limit,
                                            const Board& board);
std::string format_report(i64 hour, const ReportStats& stats);

}  // namespace engine

#endif
