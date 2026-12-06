#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

const int MAX_STRUCTURES = 128;
const int MAX_HISTORY = 64;
const int MAX_LEVEL = 5;
const int MAX_RESOURCE = 999999;
const int MAX_STEP = 50;

struct Structure {
    int id;
    int type;
    int level;
};

struct State {
    bool initialized = false;
    std::string planet;
    int tick = 0;
    int pop = 0;
    int metal = 0;
    int energy = 0;
    int food = 0;
    int science = 0;
    int alerts = 0;
    int next_id = 1;
    std::vector<Structure> structures;
};

struct PlanetConfig {
    int capacity_bonus;
    int mine_bonus;
    int solar_bonus;
    int farm_bonus;
    int metal;
    int energy;
    int food;
    int science;
    int pop;
};

struct Rates {
    int metal;
    int energy;
    int food;
    int science;
    int energy_cost;
    int food_cost;
};

struct Stats {
    int count;
    int levels;
    int capacity;
    int mean;
    int median;
    std::string dominant;
    int score;
};

struct HistoryEntry {
    std::string action;
    State snapshot;
};

std::vector<std::string> tokenize(const std::string &line);
std::string normalize_word(const std::string &text);
bool parse_integer(const std::string &text, int &value);
int type_index(const std::string &name);
std::string type_name(int type_id);
bool is_planet(const std::string &name);

State create_state(const std::string &planet);
PlanetConfig planet_config(const std::string &planet);
int base_cost(int type_id, int resource);
Structure *find_structure(State &state, int structure_id);
int total_capacity(const State &state);
int clamp_resource(int value);

bool mutate_build(State &state, int type_id, std::string &error);
bool mutate_upgrade(State &state, int structure_id, std::string &error);
bool mutate_demolish(State &state, int structure_id, std::string &error);
void advance_state(State &state, int ticks);

void history_record(std::vector<HistoryEntry> &history, const State &state,
                    const std::string &action);
bool history_undo(std::vector<HistoryEntry> &history, std::string &action,
                  State &restored);
void history_clear(std::vector<HistoryEntry> &history);

std::vector<Structure> ordered_structures(const State &state);
std::vector<Structure> list_by_type(const State &state, int type_id);
Structure *lookup_structure(State &state, int structure_id);
std::string format_structure(const Structure &item);
std::vector<std::string> list_lines(const State &state, int type_filter);
std::vector<std::string> top_lines(const State &state, int limit);
std::string state_line(const State &state);
std::string stats_line(const State &state);

int weight_for_type(int type_id);
int structure_score(const Structure &item);
std::vector<Structure> rank_structures(const State &state);

Rates compute_rates(const State &state);
Stats compute_stats(const State &state);
