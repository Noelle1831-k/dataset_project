#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

constexpr int MAX_VEHICLES = 128;
constexpr int MAX_HAZARDS = 256;
constexpr int UNDO_LIMIT = 64;
constexpr int SPEED_CAP = 5000;
constexpr int RANK_LIMIT = 1000;

using Lines = std::vector<std::string>;

struct Vehicle {
    std::string id;
    int accel = 0;
    int handling = 0;
    int mass = 0;
    int pos = 0;
    int speed = 0;
    int energy = 0;
    int spins = 0;
    int finish_tick = 0;
    std::string status = "READY";
};

struct Snapshot {
    std::string label;
    int track_len = 0;
    int base_energy = 0;
    int tick = 0;
    int total_steps = 0;
    std::vector<Vehicle> vehicles;
    std::vector<std::pair<int, int>> hazards;
};

struct RaceState {
    bool initialized = false;
    int track_len = 0;
    int base_energy = 0;
    int tick = 0;
    int total_steps = 0;
    std::map<std::string, Vehicle> vehicles;
    std::map<int, int> hazards;
    std::vector<Snapshot> undo;
};

struct RankRow {
    int score = 0;
    int pos = 0;
    int speed = 0;
    std::string id;
};

bool tokenize(const std::string &line, std::vector<std::string> &out);
bool parse_int(const std::string &tok, int &out);
bool parse_id(const std::string &tok, std::string &out);
bool arity_ok(const std::vector<std::string> &args, std::size_t want);
void emit_line(const std::string &text);
int read_bounded(const std::string &tok, int lo, int hi, int &out, std::string &err);

void reset_state(RaceState &state, int track_len, int energy);
int add_vehicle(RaceState &state, const std::string &vid, int accel, int handling, int mass);
Vehicle *find_vehicle(RaceState &state, const std::string &vid);
int hazard_level(const RaceState &state, int sector);
void set_hazard(RaceState &state, int sector, int level);
void capture(RaceState &state, const std::string &label);
std::string restore(RaceState &state);
std::vector<std::string> vehicle_ids(const RaceState &state);
int vehicle_score(const Vehicle &veh, int track_len);

Lines apply_add(RaceState &state, const std::vector<std::string> &args);
Lines apply_hazard(RaceState &state, const std::vector<std::string> &args);
Lines apply_step(RaceState &state, const std::vector<std::string> &args);
Lines apply_score(RaceState &state, const std::vector<std::string> &args);

void record(RaceState &state, const std::string &label);
bool discard(RaceState &state);
int undo_depth(const RaceState &state);
Lines apply_undo(RaceState &state, const std::vector<std::string> &args);
std::string replay_label(const RaceState &state, int index);

Lines apply_query(RaceState &state, const std::vector<std::string> &args);
Lines list_rows(RaceState &state);
Lines apply_list(RaceState &state, const std::vector<std::string> &args);
Lines apply_track(RaceState &state, const std::vector<std::string> &args);

std::vector<RankRow> ordered(const RaceState &state);
std::string leader_id(const RaceState &state);
Lines apply_rank(RaceState &state, const std::vector<std::string> &args);

int lower_median(const std::vector<int> &values);
int mean_of(int total, int count);
int finished_count(const RaceState &state);
Lines apply_stats(RaceState &state, const std::vector<std::string> &args);

Lines do_init(RaceState &state, const std::vector<std::string> &args);
bool dispatch(RaceState &state, const std::string &line, Lines &out);

#endif
