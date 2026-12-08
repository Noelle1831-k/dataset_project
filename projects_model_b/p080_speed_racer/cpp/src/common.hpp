#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Exists, Syntax, Unknown };

struct Racer {
    std::string id;
    std::string vehicle;
    std::string setup;
    int speed = 0;
    int accel = 0;
    int handling = 0;
    i64 points = 0;
    i64 races = 0;
    i64 best_ms = 0;
};

struct CommandLine {
    std::string verb;
    std::map<std::string, std::string> args;
};

extern const std::unordered_map<std::string, std::array<int, 3>> VEHICLES;
extern const std::unordered_map<std::string, std::array<int, 3>> SETUPS;
extern const std::unordered_map<std::string, std::array<int, 4>> TRACKS;
extern const std::unordered_set<std::string> WEATHERS;

bool lex_parse_line(const std::string &line, CommandLine &command, std::string &error);
bool lex_parse_int(const std::string &value, i64 low, i64 high, i64 &result);
bool lex_valid_id(const std::string &value, std::string &result);
std::string lex_choice(const std::string &value, const std::unordered_set<std::string> &allowed);
bool lex_require_keys(const std::map<std::string, std::string> &args,
                      const std::vector<std::string> &required);
bool lex_require_keys(const std::map<std::string, std::string> &args,
                      const std::vector<std::string> &required,
                      const std::vector<std::string> &optional);

std::array<int, 3> dom_effective(const Racer &racer);
bool dom_build_racer(const std::string &id, const std::string &vehicle, int speed,
                     int accel, int handling, Racer &racer, const std::string &setup = "BALANCED");

class Registry {
public:
    bool has(const std::string &id) const;
    bool add(const Racer &racer);
    Racer *get(const std::string &id);
    std::vector<Racer> all() const;
    int count() const;
    std::vector<Racer> snapshot() const;
    void restore(const std::vector<Racer> &records);
private:
    std::unordered_map<std::string, Racer> items_;
};

std::vector<std::string> ops_register(Registry &registry,
                                      const std::map<std::string, std::string> &args);
std::vector<std::string> ops_tune(Registry &registry,
                                  const std::map<std::string, std::string> &args);
std::vector<std::string> ops_race(Registry &registry,
                                  const std::map<std::string, std::string> &args);

class Journal {
public:
    void record(const std::string &label, const std::vector<Racer> &before = {});
    int size() const;
    int rollback(Registry &registry, int steps);
private:
    struct Frame {
        std::string label;
        std::vector<Racer> before;
    };
    std::vector<Frame> frames_;
};

std::vector<std::string> srch_filter(Registry &registry,
                                     const std::map<std::string, std::string> &args);
std::vector<std::string> srch_leaderboard(Registry &registry, i64 top);

i64 met_simulate(const Racer &racer, const std::string &track, const std::string &weather);
i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, int percent);
int met_outliers(const std::vector<i64> &values);
std::vector<std::string> met_report(Registry &registry, const std::string &id);
}  // namespace engine
