#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

constexpr long long MILE_CAP = 2000000000LL;
constexpr long long COST_CAP = 1000000000000LL;

struct Event {
    long long seq;
    long long mileage;
    long long cost;
    std::string stype;
};

struct Vehicle {
    std::string vid;
    long long interval;
    long long odometer;
    long long last_service;
    long long next_due;
    long long total_cost;
    long long service_count;
    std::vector<Event> events;
};

struct Action {
    std::string kind;
    std::string vid;
    long long odometer;
    long long last_service;
    long long next_due;
    long long total_cost;
    long long event_count;
};

struct Store {
    std::map<std::string, Vehicle> vehicles;
    std::vector<Action> actions;
    long long next_seq;

    Store();
    Vehicle *find(const std::string &vid);
    Vehicle *create(const std::string &vid, long long interval, long long odo);
    bool remove(const std::string &vid);
    std::vector<Vehicle *> all_vehicles();
    long long next_event_seq();
    std::size_t vehicle_count();
};

struct Parsed {
    bool is_error;
    bool is_quit;
    std::string cmd;
    std::string err;
    std::string vid;
    std::string stype;
    long long a;
    long long b;
    Parsed();
};

struct DueRow {
    long long remaining;
    std::string vid;
    long long next_due;
};

struct RankRow {
    long long rank;
    std::string vid;
    long long metric;
    long long total_cost;
    long long count;
};

struct HistorySummary {
    long long count;
    long long total;
    long long average;
    long long median;
    std::string last_type;
};

struct FleetSummary {
    long long events;
    long long cost;
    long long average;
};

bool split_line(const std::string &line, std::vector<std::string> &tokens);
bool valid_id(const std::string &text);
bool parse_integer(const std::string &text, long long &value);
bool integer_range(const std::string &text, long long low, long long high,
                   long long &value, std::string &err);
Parsed parse_command(const std::vector<std::string> &tokens);

std::string add_vehicle(Store &store, const Parsed &args, Vehicle *&out);
std::string service_vehicle(Store &store, const Parsed &args, Vehicle *&out);
std::string drive_vehicle(Store &store, const Parsed &args, Vehicle *&out);
std::string due_status(const Vehicle &vehicle);

void record_add(Store &store, const Vehicle &vehicle);
void record_service(Store &store, const Vehicle &vehicle);
void record_drive(Store &store, const Vehicle &vehicle);
std::string undo(Store &store);

std::vector<DueRow> due_list(Store &store, long long window);
std::vector<Event> history_rows(const Vehicle &vehicle);

std::vector<Vehicle *> ranked_vehicles(Store &store, long long top);
RankRow rank_row(long long rank, Vehicle *vehicle);
std::vector<RankRow> ranked_rows(Store &store, long long top);

long long median_cost(const std::vector<Event> &events);
HistorySummary history_summary(const Vehicle &vehicle);
std::string history_header(const Vehicle &vehicle);
FleetSummary fleet_summary(Store &store);
std::string rank_header(std::size_t shown, Store &store);

#endif
