#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <deque>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int YEAR_MIN = 1980;
constexpr int YEAR_MAX = 2100;
constexpr i64 MILEAGE_MAX = 10000000;
constexpr i64 INTERVAL_MIN = 1000;
constexpr i64 INTERVAL_MAX = 100000;
constexpr i64 COST_MAX = 1000000;
constexpr int MAX_VEHICLES = 64;
constexpr int MAX_RECORDS = 64;
constexpr int JOURNAL_LIMIT = 1024;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Empty,
    Syntax,
    Value,
    Range,
    Exists,
    Capacity,
};

class EngineError : public std::runtime_error {
public:
    explicit EngineError(Status code);
    Status code() const;
private:
    Status code_;
};

std::string status_code(Status status);
bool is_service_type(const std::string& kind);

struct ServiceRecord {
    int seq = 0;
    std::string kind;
    i64 km = 0;
    i64 cost = 0;
};

struct Vehicle {
    std::string id;
    std::string make;
    int year = 0;
    i64 mileage = 0;
    i64 interval = 0;
    i64 due = 0;
    int services = 0;
    i64 cost = 0;
    std::string last_type = "-";
    std::vector<ServiceRecord> records;
};

struct Parsed {
    std::string command;
    std::unordered_map<std::string, std::string> args;
};

bool parse_line(const std::string& line, Parsed& parsed);
i64 decode_int(const std::string& raw, i64 low, i64 high);
std::string decode_text(const std::string& raw, int low, int high);
std::vector<std::string> require_keys(
    const Parsed& parsed, const std::vector<std::string>& names);
void allow_keys(const Parsed& parsed, const std::vector<std::string>& names);
i64 optional_int(
    const Parsed& parsed, const std::string& name, i64 low, i64 high, i64 fallback);

Vehicle build_vehicle(const std::string& id, const std::string& make, int year,
                      i64 mileage, i64 interval);
ServiceRecord build_record(const Vehicle& vehicle, int seq, const std::string& kind,
                           i64 km, i64 cost);
std::string normalize_type(const std::string& raw);
std::string due_status(i64 remaining, i64 interval);

class Registry {
public:
    int count() const;
    Vehicle* find(const std::string& id);
    const Vehicle* find(const std::string& id) const;
    void add(Vehicle vehicle);
    bool remove(const std::string& id);
    void replace(Vehicle vehicle);
    std::vector<Vehicle*> values();
    std::vector<const Vehicle*> const_values() const;
private:
    std::unordered_map<std::string, Vehicle> items_;
    std::vector<std::string> order_;
};

int registry_size(const Registry& registry);
Vehicle* registry_lookup(Registry& registry, const std::string& id);
const Vehicle* registry_lookup_const(const Registry& registry, const std::string& id);
Status registry_insert(Registry& registry, Vehicle vehicle);
bool registry_erase(Registry& registry, const std::string& id);
bool registry_restore(Registry& registry, const Vehicle& vehicle);
std::vector<const Vehicle*> registry_visible(const Registry& registry);
int registry_totals(const Registry& registry, int* services, i64* cost);

class Journal {
public:
    explicit Journal(int limit = JOURNAL_LIMIT);
    int depth() const;
    bool can_record() const;
    void record_register(const std::string& id);
    void record_service(const Vehicle& snapshot);
    int rollback(int steps, Registry& registry);
private:
    struct Entry {
        std::string kind;
        std::string id;
        Vehicle snapshot;
    };
    int limit_;
    std::deque<Entry> entries_;
};

int journal_depth_count(const Journal& journal);
Status journal_record_register(Journal& journal, const std::string& id);
Status journal_record_service(Journal& journal, const Vehicle& snapshot);
int journal_replay(Journal& journal, Registry& registry, int steps);

struct DueState {
    i64 remaining;
    std::string status;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::string apply_register(const Parsed& parsed);
    std::string apply_service(const Parsed& parsed);
    DueState due_snapshot(const Vehicle& vehicle) const;
private:
    Registry& registry_;
    Journal& journal_;
};

std::string operation_register(OperationEngine& engine, const Parsed& parsed);
std::string operation_service(OperationEngine& engine, const Parsed& parsed);
DueState operation_due(const OperationEngine& engine, const Vehicle& vehicle);

std::vector<const Vehicle*> sorted_by_due(
    const std::vector<const Vehicle*>& vehicles, const OperationEngine& engine);
std::vector<const ServiceRecord*> history_records(const Vehicle& vehicle);
bool in_year_range(const Vehicle& vehicle, int year_min, int year_max);
std::vector<const ServiceRecord*> matching_records(
    const Vehicle& vehicle, const std::string& kind);
std::vector<const Vehicle*> select_report_vehicles(
    const std::vector<const Vehicle*>& vehicles, int year_min, int year_max,
    const std::string& kind);
struct RankRow {
    std::string id;
    int services;
    i64 cost;
};
std::vector<RankRow> rank_leaderboard(
    const std::vector<const Vehicle*>& vehicles, const std::string& kind, int limit);
std::vector<i64> collect_costs(
    const std::vector<const Vehicle*>& vehicles, const std::string& kind);

class MetricsCalculator {
public:
    explicit MetricsCalculator(std::vector<i64> costs);
    i64 total() const;
    int count() const;
    i64 average() const;
    i64 median() const;
    i64 percentile(int percent) const;
    struct Summary {
        int vehicles;
        int services;
        i64 cost;
        i64 avg;
        i64 median;
        i64 p90;
    };
    Summary summary(int vehicle_count) const;
private:
    std::vector<i64> costs_;
    i64 total_;
};

std::string render_summary(const MetricsCalculator::Summary& summary);
std::string render_rank(int position, const RankRow& row);

}  // namespace engine

#endif
