#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
    explicit Fault(std::string value) : code(std::move(value)) {}
};

struct Line {
    std::string command;
    std::map<std::string, std::string> args;
    bool blank = false;
};

struct Car {
    std::string car_id;
    int speed = 0;
    int accel = 0;
    int grip = 0;
    int damage = 0;
    int races = 0;
    int dnf = 0;
    int points = 0;
    int best = 0;
    int tune = 0;
};

struct RaceResult {
    std::string car_id;
    std::string track;
    std::string mode;
    int points = 0;
    int ticks = 0;
    int damage = 0;
    std::string status;
};

struct Action {
    std::string kind;
    std::string car_id;
    bool has_previous = false;
    Car previous;
    std::size_t result_count = 0;
};

const int SPEED_MIN = 100;
const int SPEED_MAX = 400;
const int ACCEL_MIN = 10;
const int ACCEL_MAX = 100;
const int GRIP_MIN = 10;
const int GRIP_MAX = 100;
const int DAMAGE_LIMIT = 100;
const std::size_t MAX_CARS = 64;
const std::size_t MAX_RESULTS = 256;

Line parse_line(const std::string &raw);
i64 parse_i64(const std::string &raw);
i64 int_in(const std::string &raw, i64 low, i64 high);
std::string token_in(const std::string &raw, std::size_t low = 1, std::size_t high = 15);
void require_keys(const std::map<std::string, std::string> &args,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &optional = {});

bool is_retired(const Car &car);
Car build_car(const std::map<std::string, std::string> &args);
i64 track_signature(const std::string &track);
RaceResult build_result(const Car &car, const std::string &track,
                        const std::string &mode, int &new_damage);
void apply_result(Car &car, const RaceResult &result, int new_damage);

class Repository {
public:
    Car *find(const std::string &car_id);
    Car &get(const std::string &car_id);
    void add(const Car &car);
    void remove(const std::string &car_id);
    void restore(const Car &car);
    std::vector<Car> cars() const;
    std::size_t size() const;
    std::size_t result_count() const;
    void append_result(const RaceResult &result);
    void truncate_results(std::size_t count);
    i64 total_points() const;
    i64 total_races() const;

private:
    std::unordered_map<std::string, Car> cars_;
    std::vector<RaceResult> results_;
};

class JournalLog {
public:
    void record(const std::string &kind, const std::string &car_id,
                const Car *previous, std::size_t result_count);
    std::size_t remaining() const;
    std::vector<std::string> rollback(int steps, Repository &repository);

private:
    std::deque<Action> actions_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repository, JournalLog &journal);
    std::vector<std::string> register_car(const std::map<std::string, std::string> &args);
    std::vector<std::string> tune(const std::map<std::string, std::string> &args);
    std::vector<std::string> race(const std::map<std::string, std::string> &args);

private:
    Repository &repo_;
    JournalLog &journal_;
};

std::string assess(const Car &car);
std::vector<std::string> filter_cars(const Repository &repository,
                                     const std::map<std::string, std::string> &args);
std::vector<Car> order_cars(std::vector<Car> cars, const std::string &sort_key);
std::vector<std::string> leaderboard(const Repository &repository, int top_k,
                                     const std::string &sort_key);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Repository &repository);
    std::vector<int> points() const;
    i64 total() const;
    i64 mean() const;
    i64 median() const;
    std::string summary_line() const;

private:
    const Repository &repo_;
};

std::string format_summary(const Repository &repository);
std::string format_error(const std::string &code);

struct RouteResult {
    std::vector<std::string> lines;
    bool stop = false;
};

class CommandRouter {
public:
    CommandRouter();
    RouteResult route(const std::string &command,
                      const std::map<std::string, std::string> &args);

private:
    Repository repository_;
    JournalLog journal_;
    OperationEngine engine_;
};

} // namespace engine
