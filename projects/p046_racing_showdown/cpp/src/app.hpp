#ifndef RACING_SHOWDOWN_APP_HPP
#define RACING_SHOWDOWN_APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Eff {
    long long power;
    long long grip;
    long long mass;
};

struct Car {
    std::string cid;
    std::string klass;
    long long power;
    long long grip;
    long long weight;
    long long level;
    long long slots;
};

struct RaceEntry {
    std::string id;
    long long time;
    long long score;
    long long dist;
};

struct Garage {
    std::map<std::string, Car> cars;
    std::vector<RaceEntry> races;
};

struct Record {
    std::string action;
    std::string id;
    long long prev;
    long long power;
    long long grip;
    long long slots;
};

struct Timeline {
    std::vector<Record> records;
};

struct Outcome {
    std::string text;
    bool hasRecord;
    Record record;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool valid_id(const std::string &text);
bool valid_class(const std::string &text);
bool valid_feat(const std::string &text);
bool in_range(long long value, long long low, long long high);
Outcome error_outcome(const std::string &code);

Eff car_effective(const Car &car);
std::string build_car(const std::vector<std::string> &args, Car &out);
Car *garage_get(Garage &garage, const std::string &cid);
void garage_insert(Garage &garage, const Car &car);
bool garage_remove(Garage &garage, const std::string &cid);
long long garage_drop_races(Garage &garage, const std::string &cid);
RaceEntry garage_pop_race(Garage &garage);
std::vector<std::string> garage_sorted_ids(const Garage &garage);
void garage_totals(const Garage &garage, long long &cars, long long &races,
                   long long &upgrades, long long &feats);

void simulate(const Car &car, long long track, long long obstacles,
              long long powerups, long long &ticks, long long &score,
              long long &dist);
Outcome cmd_car(Garage &garage, const std::vector<std::string> &args);
Outcome cmd_upgrade(Garage &garage, const std::vector<std::string> &args);
Outcome cmd_race(Garage &garage, const std::vector<std::string> &args);
Outcome cmd_feat(Garage &garage, const std::vector<std::string> &args);

void timeline_push(Timeline &timeline, const Outcome &outcome);
std::string timeline_undo(Timeline &timeline, Garage &garage);

std::string cmd_list(Garage &garage, const std::vector<std::string> &args);
std::string cmd_rank(Garage &garage, const std::vector<std::string> &args);
std::string cmd_stats(Garage &garage, const std::vector<std::string> &args);

std::string dispatch(Garage &garage, Timeline &timeline,
                     const std::string &verb,
                     const std::vector<std::string> &args);

#endif
