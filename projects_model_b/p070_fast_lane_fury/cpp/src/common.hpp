#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Syntax, Duplicate, NoHistory, Unknown };

struct Command {
    std::string name;
    std::map<std::string, std::string> params;
    Status status = Status::Ok;
};

struct Racer {
    std::string ident;
    std::string car;
    i64 speed = 0;
    i64 grip = 0;
    i64 runs = 0;
    i64 points = 0;
    i64 best = 0;
};

struct Snapshot {
    i64 rev = 0;
    std::vector<Racer> racers;
};

struct MetricsSummary {
    i64 count = 0;
    i64 mean_x10 = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
    std::string top = "none";
};

Command lex_parse(const std::string& line);
bool lex_parse_int(const std::string& text, i64& value);
bool lex_has_keys(const Command& command, const std::vector<std::string>& required,
                  const std::vector<std::string>& optional);
const char* lex_error_text(Status status);
std::string lex_upper(std::string text);

bool dom_normalize_id(const std::string& raw, std::string& ident);
bool dom_normalize_car(const std::string& raw, std::string& car);
i64 dom_score(i64 speed, i64 grip, i64 boost, i64 laps);
i64 dom_lap(i64 speed, i64 grip, i64 boost);
std::string dom_status_for(i64 points);
Racer dom_make_racer(const std::string& ident, const std::string& car, i64 speed, i64 grip);

class Registry {
public:
    Registry() = default;
    bool add(const Racer& racer);
    Racer* find(const std::string& ident);
    const Racer* find(const std::string& ident) const;
    bool remove(const std::string& ident);
    std::vector<Racer> all_racers() const;
    int count() const;
    i64 total_runs() const;
    i64 total_points() const;
    i64 revision() const { return revision_; }
    i64 bump_revision() { return ++revision_; }
    Snapshot snapshot() const;
    void restore(const Snapshot& state);
private:
    std::unordered_map<std::string, Racer> entries_;
    i64 revision_ = 0;
};

class Journal {
public:
    Journal() = default;
    void record(const std::string& event, const std::string& ident, const Registry& registry);
    bool rollback(int steps, Snapshot& restored);
    int depth() const { return static_cast<int>(snapshots_.size()); }
    int event_count() const;
    std::pair<std::string, std::string> last_event() const;
private:
    std::deque<std::pair<std::string, std::string>> events_;
    std::deque<Snapshot> snapshots_;
};

std::vector<Racer> srch_apply_filter(const std::vector<Racer>& racers, i64 min_speed,
                                     const std::optional<std::string>& car, i64 top,
                                     const std::string& sort_key);

MetricsSummary met_calculate(const std::vector<Racer>& racers);
std::string met_render_row(const Racer& racer);
std::vector<std::string> met_render_report(const MetricsSummary& summary, i64 total_runs,
                                           i64 total_points);

class OperationEngine {
public:
    OperationEngine() = default;
    bool execute(const std::string& line, std::vector<std::string>& lines, bool& stop);
private:
    std::vector<std::string> register_command(const Command& command);
    std::vector<std::string> run_command(const Command& command);
    std::vector<std::string> retire_command(const Command& command);
    std::vector<std::string> filter_command(const Command& command);
    std::vector<std::string> report_command(const Command& command);
    std::vector<std::string> rollback_command(const Command& command);
    void record_mutation(const std::string& event, const std::string& ident);
    static bool number(const Command& command, const std::string& key, i64 low, i64 high, i64& out);
    static std::vector<std::string> error(Status status);
    Registry registry_;
    Journal journal_;
};

}  // namespace engine
