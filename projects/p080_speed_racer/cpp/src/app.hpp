#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

const int MAX_CARS = 48;
const int MAX_RACES = 300;
const int MAX_UNDO = 400;
const long long INT_LIMIT = 9007199254740991LL;

extern const char *const MODE_NAMES[3];
extern const char *const TRACK_NAMES[4];
extern const char *const WEATHER_NAMES[3];

struct Car {
    std::string cid;
    int hp;
    int mass;
    int grip;
    int mode;
    int tuned;
    Car();
    Car(const std::string &id, int power, int weight, int traction, int kind);
};

struct Race {
    int rid;
    std::string cid;
    int track;
    int ticks;
    int laps;
    long long total;
    Race();
    Race(int id, const std::string &car, int venue, int steps, int rounds, long long score);
};

struct State {
    std::string name;
    bool initialized;
    std::vector<Car> cars;
    std::vector<Race> races;
    int weather;
    int overrides[4];
    State();
    void reset(const std::string &new_name);
    Car *find_car(const std::string &cid);
    const Car *find_car(const std::string &cid) const;
};

struct History {
    std::vector<State> frames;
    History();
    int depth() const;
    bool can_undo() const;
    void push(const State &state);
    void undo(State &state);
    void clear();
};

std::string to_upper(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool parse_bounded(const std::string &text, long long low, long long high, int &out);
int index_of(const char *const *table, int count, const std::string &text);
int mode_index(const std::string &text);
int track_index(const std::string &text);
int weather_index(const std::string &text);
bool valid_id(const std::string &text);

int max_rid(const State &state);
std::vector<Race> races_for(const State &state, const std::string &cid);

long long simulate(int hp, int mass, int grip, int mode, int tuned,
                   int track, int ticks, int laps, int weather);
long long race_score(long long total, int mass);
int weather_for(const State &state, int track);
long long score_of_race(const State &state, const Race &race);
const Race *best_race(const State &state, const std::string &cid);
long long best_score(const State &state);

struct GlobalStats {
    int cars;
    int count;
    long long total;
    long long avg;
    long long best;
};

struct CarStats {
    int count;
    long long total;
    long long avg;
    long long best;
};

GlobalStats global_stats(const State &state);
CarStats car_stats(const State &state, const std::string &cid);

std::string car_line(const Car &car);
std::vector<std::string> cmd_query(const State &state, const std::vector<std::string> &args);
std::vector<std::string> cmd_rank(const State &state, const std::vector<std::string> &args);
std::vector<std::string> cmd_stats(const State &state, const std::vector<std::string> &args);

std::string cmd_add_car(State &state, History &hist, const std::vector<std::string> &args);
std::string cmd_tune(State &state, History &hist, const std::vector<std::string> &args);
std::string cmd_race(State &state, History &hist, const std::vector<std::string> &args);
std::string cmd_weather(State &state, History &hist, const std::vector<std::string> &args);

std::vector<std::string> handle(State &state, History &hist, const std::string &line, bool &stop);
int run();
