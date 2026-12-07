#ifndef TRAFFIC_COMMON_HPP
#define TRAFFIC_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 OPEN = 0;
constexpr i64 CLOSED = 1;
constexpr i64 INCIDENT_PENALTY_BPS = 900;
constexpr i64 CONGESTION_CAP_BPS = 10000;

inline constexpr i64 DEMAND_FACTORS[24] = {
    6200, 5600, 5200, 5400, 6100, 7200, 8500, 9600,
    10400, 10100, 9300, 9000, 9200, 9500, 9800, 10300,
    11000, 11800, 12200, 11400, 9800, 8500, 7600, 6900,
};

enum class Status { Ok = 0, BadArg, NotFound, Empty };
enum class SegmentStatus { Open = 0, Closed = 1 };

struct Segment {
    std::string sid;
    std::string origin;
    std::string dest;
    i64 length_m = 0;
    i64 speed_kph = 0;
    i64 capacity_vph = 0;
    i64 volume_vph = 0;
    i64 incidents = 0;
    i64 status = OPEN;
    i64 seq = 0;
};

class EngineError {
public:
    explicit EngineError(std::string value) : code(std::move(value)) {}
    std::string code;
};

using Pairs = std::map<std::string, std::string>;

struct ParsedLine {
    std::string command;
    std::vector<std::string> tokens;
};

ParsedLine lex_tokenize(const std::string &line);
Pairs lex_pairs(const std::vector<std::string> &tokens);
i64 lex_int(const Pairs &pairs, const std::string &key, i64 minimum,
            i64 maximum, bool required = false, i64 fallback = 0);
std::string lex_id(const Pairs &pairs, const std::string &key,
                   bool required = true, const std::string &fallback = "");
i64 lex_status(const Pairs &pairs, i64 fallback);
void lex_reject_extra(const Pairs &pairs, const std::vector<std::string> &allowed);

std::string dom_status_name(i64 status);
i64 dom_base_time_sec(const Segment &segment);
i64 dom_demand_volume(const Segment &segment, i64 horizon);
i64 dom_congestion_bps(const Segment &segment, i64 horizon);
i64 dom_delay_sec(const Segment &segment, i64 horizon);
std::string dom_level_name(i64 value);
bool dom_invariant(const Segment &segment);

class Registry {
public:
    i64 allocate_seq();
    void add(const Segment &segment);
    const Segment &get(const std::string &sid) const;
    void drop(const std::string &sid);
    void restore(const Segment &segment);
    bool contains(const std::string &sid) const;
    std::vector<Segment> values() const;
    std::size_t count() const;
    i64 total_volume() const;
    i64 total_capacity() const;
    i64 open_count() const;

private:
    std::map<std::string, Segment> segments_;
    i64 next_seq_ = 0;
};

struct JournalEntry {
    std::string kind;
    std::string sid;
    bool has_before = false;
    bool has_after = false;
    Segment before;
    Segment after;
};

class JournalLog {
public:
    void record(const std::string &kind, const std::string &sid,
                const Segment *before, const Segment *after);
    std::size_t size() const;
    bool empty() const;
    i64 rewind(Registry &repository, i64 count);
    std::vector<std::string> kinds() const;

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &repository, JournalLog &journal)
        : repository_(repository), journal_(journal) {}

    std::vector<std::string> handle_register(const Pairs &pairs);
    std::vector<std::string> handle_update(const Pairs &pairs);
    std::vector<std::string> handle_remove(const Pairs &pairs);
    std::vector<std::string> handle_rollback(const Pairs &pairs);
    bool requires_alert(const Segment &segment) const;

private:
    std::vector<std::string> mutation_lines(const std::string &verb,
                                            const Segment &segment) const;
    Registry &repository_;
    JournalLog &journal_;
};

std::vector<std::string> srch_forecast(const Registry &repository, const Pairs &pairs);
std::vector<std::string> srch_route(const Registry &repository, const Pairs &pairs);
std::vector<std::string> srch_report(const Registry &repository, const Pairs &pairs);

struct MetricsSnapshot {
    i64 segments = 0;
    i64 mean_congestion = 0;
    i64 median_congestion = 0;
    i64 p90_congestion = 0;
    i64 mean_delay = 0;
    i64 total_volume = 0;
};

class MetricsCalculator {
public:
    i64 mean(const std::vector<i64> &values) const;
    i64 median(const std::vector<i64> &values) const;
    i64 percentile(const std::vector<i64> &values, i64 percent) const;
    MetricsSnapshot snapshot(const std::vector<Segment> &segments) const;
};

std::vector<std::string> met_format_report(const std::vector<Segment> &all_segments,
                                           std::size_t matched,
                                           const std::vector<Segment> &shown);

}  // namespace engine

#endif
