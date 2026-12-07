#ifndef RACING_DASH_COMMON_HPP
#define RACING_DASH_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
constexpr i64 TRACK_LEN = 10000;
constexpr int MAX_CARS = 8;
constexpr i64 ENERGY_START = 100;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class CarStatus { Active, Finished, Retired };

struct Race {
    bool initialized = false;
    std::string track = "none";
    i64 laps = 0;
    i64 tick = 0;
    i64 finish_count = 0;
};

struct Car {
    std::string car_id;
    std::string name;
    i64 power = 0;
    i64 grip = 0;
    i64 lane = 0;
    bool gridded = false;
    i64 dist = 0;
    i64 energy = ENERGY_START;
    CarStatus status = CarStatus::Active;
    i64 finish_tick = -1;
    i64 finish_seq = -1;
};

struct Snapshot {
    Race race;
    std::vector<Car> cars;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
    std::string error;
    bool blank = false;
};

ParsedLine lex_decode(const std::string &line);
Status lex_parse_int(const std::string &text, i64 low, i64 high, i64 &value);
std::string lex_valid_id(const std::string &value, bool &ok);
std::string lex_valid_name(const std::string &value, int low, int high,
                           bool &ok);

Car dom_make_car(const std::string &car_id, const std::string &name,
                 i64 power, i64 grip);
i64 dom_tick_gain(const Car &car, i64 tick);
i64 dom_energy_cost(const Car &car);
bool dom_apply_tick(Car &car, i64 tick, i64 race_laps);
std::string dom_attack_ready(const Car &attacker, const Car &target);
std::string dom_status_name(CarStatus status);

class Registry {
public:
    void reset();
    bool add(const Car &car);
    Car *find(const std::string &car_id);
    bool contains(const std::string &car_id) const;
    std::size_t count() const;
    std::vector<std::string> sorted_ids() const;
    std::vector<Car *> all_cars();
    std::size_t gridded_count() const;
    std::size_t status_count(CarStatus status) const;
    std::size_t finished_count() const;
    std::vector<Car> snapshot() const;
    void restore(const std::vector<Car> &records);

private:
    std::unordered_map<std::string, Car> cars_;
};

class Journal {
public:
    void clear();
    void record(const Race &race, Registry &registry);
    std::size_t size() const;
    bool undo(i64 steps, Race &race, Registry &registry);

private:
    std::deque<Snapshot> history_;
};

class OperationEngine {
public:
    OperationEngine();
    std::string init_race(const std::string &track, i64 laps);
    std::string register_car(const std::string &car_id, const std::string &name,
                             i64 power, i64 grip);
    std::string grid(const std::string &car_id, i64 lane);
    std::string step(i64 ticks);
    std::string attack(const std::string &attacker_id,
                       const std::string &target_id);
    std::string undo(i64 steps);
    const Race &race() const;
    Registry &registry();
    std::size_t history_size() const;

private:
    Race race_;
    Registry registry_;
    Journal journal_;
};

i64 srch_laps_of(const Car &car);
std::vector<Car *> srch_filter_cars(const std::vector<Car *> &cars,
                                   const std::string &status_filter,
                                   i64 min_energy);
std::vector<Car *> srch_sort_cars(std::vector<Car *> cars,
                                 const std::string &mode);
std::vector<Car *> srch_leaderboard(const std::vector<Car *> &cars,
                                   const std::string &status_filter,
                                   i64 min_energy, const std::string &mode,
                                   std::size_t top_k);

i64 met_mean(const std::vector<i64> &values);
i64 met_median(std::vector<i64> values);
i64 met_percentile90(std::vector<i64> values);
std::string met_render_state(const Race &race, const Registry &registry,
                             std::size_t history);
std::string met_render_row(std::size_t position, const Car &car);
std::string met_render_standings(const std::vector<Car *> &cars,
                                 std::size_t top_k);
std::string met_render_stats(const std::vector<Car *> &cars);

}  // namespace engine

#endif
