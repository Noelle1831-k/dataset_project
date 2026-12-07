#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr i64 kFinishLine = 12000;
inline constexpr i64 kStartEnergy = 1000;
inline constexpr i64 kLowEnergy = 250;

struct Racer {
    std::string id;
    std::string craft;
    i64 accel = 0;
    i64 handling = 0;
    i64 distance = 0;
    i64 energy = kStartEnergy;
    std::string status = "READY";
    i64 runs = 0;
    i64 best_gain = 0;
};

struct LexResult {
    bool ok = false;
    std::string error;
    std::map<std::string, std::string> fields;
};

bool parse_integer(const std::string &text, i64 minimum, i64 maximum, i64 &out);
bool valid_identifier(const std::string &text);
std::string trim_copy(const std::string &text);
std::vector<std::string> tokenize_line(const std::string &line);
LexResult decode_fields(const std::vector<std::string> &tokens);
std::string validate_fields(const std::map<std::string, std::string> &fields,
                            const std::vector<std::string> &allowed,
                            const std::vector<std::string> &required);
bool canonical_choice(const std::string &value,
                      const std::vector<std::string> &choices,
                      std::string &out);

std::vector<std::string> craft_names();
std::vector<std::string> status_names();
Racer build_racer(const std::string &id, const std::string &craft,
                  i64 accel, i64 handling);
i64 capacity(const Racer &racer);
i64 segment_gain(const Racer &racer, i64 throttle, i64 steer);
i64 energy_cost(const Racer &racer, i64 throttle, i64 steer);
std::string status_for(i64 distance, i64 energy);

class Registry {
public:
    void add(const Racer &racer);
    Racer *get(const std::string &id);
    const Racer *get(const std::string &id) const;
    std::size_t count() const;
    std::vector<const Racer *> sorted_all() const;
    Registry snapshot() const;
    void restore(const Registry &snapshot);
    std::map<std::string, i64> status_counts() const;

private:
    std::map<std::string, Racer> entities_;
    i64 registration_sequence_ = 0;
};

class Journal {
public:
    void record(const Registry &snapshot);
    bool rollback(i64 count, Registry &target);
    std::size_t depth() const;

private:
    std::deque<Registry> snapshots_;
};

std::vector<const Racer *> filter_racers(const std::vector<const Racer *> &racers,
                                         const std::string &craft,
                                         const std::string &status);
std::vector<const Racer *> rank_racers(std::vector<const Racer *> racers, i64 limit);
std::string render_racer(const Racer &racer);

struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 ready = 0;
    i64 active = 0;
    i64 low = 0;
    i64 finished = 0;
};

Stats summarize(const std::vector<const Racer *> &racers);
std::string render_stats(const Stats &summary);

class Engine {
public:
    std::vector<std::string> register_racer(const std::map<std::string, std::string> &fields);
    std::vector<std::string> run(const std::map<std::string, std::string> &fields);
    std::vector<std::string> tune(const std::map<std::string, std::string> &fields);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &fields);
    std::vector<std::string> filter(const std::map<std::string, std::string> &fields);
    std::vector<std::string> leaderboard(const std::map<std::string, std::string> &fields);

private:
    Registry registry_;
    Journal journal_;
};

}  // namespace engine
