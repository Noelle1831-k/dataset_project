#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Car {
    std::string cid;
    int speed;
    int eff;
    int pos;
    int fuel;
    int elapsed;
    int points;
    int finished;
};

struct Snapshot {
    std::string label;
    std::vector<Car> cars;
    int retired;
};

struct State {
    bool initialized;
    int track_len;
    int time_limit;
    int fuel_cap;
    std::vector<Car> cars;
    int retired;
    std::vector<Snapshot> history;
};

std::vector<std::string> parse_line(const std::string &line);
bool parse_int(const std::string &text, int low, int high, int &value);
bool parse_id(const std::string &text);

State fresh_state();
void reset_state(State &state, int track_len, int time_limit, int fuel_cap);
int find_index(const State &state, const std::string &cid);
Car *find_car(State &state, const std::string &cid);
bool add_car(State &state, const std::string &cid, int speed, int eff);
void remove_car(State &state, int index);

bool record(State &state, const std::string &label);
bool undo(State &state, std::string &label);

std::string cmd_init(State &state, const std::vector<std::string> &args);
std::string cmd_add(State &state, const std::vector<std::string> &args);
std::string cmd_tune(State &state, const std::vector<std::string> &args);
std::string cmd_retire(State &state, const std::vector<std::string> &args);
std::string cmd_drive(State &state, const std::vector<std::string> &args);

std::string cmd_status(State &state, const std::vector<std::string> &args);
std::string cmd_rank(State &state, const std::vector<std::string> &args);
std::string cmd_stats(State &state, const std::vector<std::string> &args);
