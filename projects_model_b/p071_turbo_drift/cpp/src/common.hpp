#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, Duplicate, NotFound, Empty, Syntax, UnknownCommand };

inline const char *status_text(Status status) {
    switch (status) {
    case Status::BadArg: return "BAD_ARG";
    case Status::Duplicate: return "DUPLICATE";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Syntax: return "SYNTAX";
    case Status::UnknownCommand: return "UNKNOWN_COMMAND";
    default: return "SYNTAX";
    }
}

constexpr i64 MAX_CARS = 256;
constexpr i64 ALERT_SCORE = 1500;
constexpr i64 MAX_WEIGHT = 100;

struct Car {
    std::string car_id;
    std::string name;
    i64 power = 0;
    i64 grip = 0;
    i64 weight = 80;
    i64 runs = 0;
    i64 total = 0;
    i64 best = 0;
    i64 tunes = 0;
    bool alert = false;
};

struct Lexed {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Fault {
    Status status;
    explicit Fault(Status code) : status(code) {}
};

struct RegisterResult { std::string car; std::string name; };
struct TuneResult { std::string car; i64 power = 0; i64 grip = 0; };
struct RunResult { std::string car; i64 score = 0; i64 best = 0; i64 runs = 0; };
struct RankRow { i64 rank = 0; std::string car; i64 best = 0; i64 total = 0; i64 runs = 0; };
struct Metrics { i64 cars = 0; i64 runs = 0; i64 best = 0; i64 total = 0;
                 i64 mean = 0; i64 median = 0; i64 p90 = 0; i64 alerts = 0; };

i64 decode_int(const std::string &text);
std::string decode_text(const std::string &text, std::size_t max_len = 16);
bool tokenize_line(const std::string &line, Lexed &out);
void require_keys(const std::map<std::string, std::string> &fields,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &optional = {});
Car clone_car(const Car &car);
Car build_car(const std::map<std::string, std::string> &fields);
i64 drift_score(i64 power, i64 grip, i64 weight, i64 angle, i64 combo, i64 speed);
i64 clamp_value(i64 value, i64 low, i64 high);
void apply_tune(Car &car, i64 power_delta, i64 grip_delta);
void record_run(Car &car, i64 score);

class Registry {
public:
    bool add(const Car &car);
    Car *get(const std::string &car_id);
    const Car *get(const std::string &car_id) const;
    bool has(const std::string &car_id) const;
    std::size_t count() const;
    void note_run();
    i64 run_count() const;
    std::vector<Car> all_cars() const;
    std::map<std::string, Car> snapshot() const;
    void restore(const std::map<std::string, Car> &snapshot);
private:
    std::map<std::string, Car> cars_;
    i64 runs_ = 0;
};

class Journal {
public:
    explicit Journal(Registry &registry);
    void capture();
    std::size_t depth() const;
    bool can_rollback(i64 steps) const;
    i64 rollback(i64 steps);
private:
    Registry &registry_;
    std::vector<std::map<std::string, Car>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    RegisterResult register_car(const std::map<std::string, std::string> &fields);
    TuneResult tune(const std::map<std::string, std::string> &fields);
    RunResult run(const std::map<std::string, std::string> &fields);
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<RankRow> filter_cars(const std::vector<Car> &cars, i64 min_score,
                                 const std::string *car_id);
std::vector<RankRow> leaderboard(const std::vector<Car> &cars, i64 limit,
                                 i64 min_score, const std::string *car_id);
Metrics evaluate_metrics(const std::vector<Car> &cars, i64 run_count);
std::string render_report(const Metrics &metrics);
std::string render_rank(const RankRow &row);
}
