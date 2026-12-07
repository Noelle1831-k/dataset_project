#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Car {
    std::string id;
    std::string name;
    int speed;
    int grip;
    int reliability;
};

struct RaceResult {
    std::string track;
    std::string car;
    int ms;
    int seq;
};

struct TrackProfile {
    int laps;
    int length_m;
    int turns;
    int surface_bp;
};

struct State {
    std::vector<Car> cars;
    std::vector<RaceResult> results;
    int seq;
};

struct Stats {
    int cars;
    int races;
    bool has_time;
    int best;
    int worst;
    int mean;
    int median;
};

const int kMaxCars = 200;
const int kMaxResults = 5000;
const int kHashMod = 1000003;
const int kMaxDepth = 64;
const int kMaxLimit = 100;
const int kDefaultLimit = 10;

std::vector<std::string> tokenize(const std::string &line);
bool is_ascii_alnum(char ch);
bool parse_int(const std::string &text, long long &out);
bool parse_range(const std::string &text, int low, int high, int &out);
bool valid_token(const std::string &text, int limit);
bool parse_track(const std::string &text, std::string &out);

int fold_code(const std::string &text);
State new_state();
Car *find_car(State &state, const std::string &cid);
int car_index(State &state, const std::string &cid);
State clone_state(const State &state);
TrackProfile track_profile(const std::string &code);

const char *add_car(State &state, const std::string &cid, const std::string &name,
                    int speed, int grip, int rel);
bool field_bounds(const std::string &field, int &low, int &high);
const char *update_car(State &state, const std::string &cid, const std::string &field,
                       int value);
const char *delete_car(State &state, const std::string &cid);
int race_time(const std::string &track, const Car &car);
bool record_race(State &state, const std::string &track, const Car &car, int &total);

void push_snapshot(std::vector<State> &history, const State &state);
bool pop_snapshot(std::vector<State> &history, State &out);
bool rewind(std::vector<State> &history, State &state);
int history_depth(const std::vector<State> &history);

void list_cars(const State &state, int min_speed, std::vector<Car> &out);
void cars_on_track(const State &state, const std::string &track, std::vector<std::string> &out);
bool fastest_for(const State &state, const std::string &track, const std::string &cid,
                 RaceResult &out);

void sort_rows(std::vector<RaceResult> &rows);
void rank_track(const State &state, const std::string &track, int limit,
                std::vector<RaceResult> &out);
int clamp_limit(int value);

Stats compute_stats(const State &state);
int median_of(const std::vector<int> &ordered);
std::string format_stats(const Stats &stats);

std::vector<std::string> dispatch(State &state, std::vector<State> &history,
                                  const std::string &line);

#endif
