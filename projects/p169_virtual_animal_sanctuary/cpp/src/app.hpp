#pragma once

#include <string>
#include <vector>

struct Animal {
    std::string id;
    std::string species;
    std::string zone;
    int age;
    int health;
    int food;
};

struct Snapshot {
    std::vector<Animal> animals;
    int food;
    int released;
    int steps;
    std::string label;
};

struct State {
    bool initialized;
    int capacity;
    int food;
    int released;
    int steps;
    std::vector<Animal> animals;
    std::vector<Snapshot> history;
};

struct Ranked {
    int score;
    std::string id;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool parse_range(const std::string &token, int low, int high, int &value);
bool valid_id(const std::string &token);
bool parse_species(const std::string &token, std::string &species);
bool parse_zone(const std::string &token, std::string &zone);

State new_state();
State init_state(int capacity, int food);
int find_index(const State &state, const std::string &animal_id);
Animal *find_animal(State &state, const std::string &animal_id);
bool add_animal(State &state, const Animal &animal);
bool remove_animal(State &state, int index, Animal &removed);
Snapshot snapshot(const State &state);
void restore(State &state, const Snapshot &record);
int count_animals(const State &state);

void record(State &state, const std::string &label);
std::string undo(State &state);
int depth(const State &state);
std::string last_label(const State &state);

int clamp_value(int value, int low, int high);
std::string rescue(State &state, const std::vector<std::string> &tokens);
std::string care(State &state, const std::vector<std::string> &tokens);
std::string move(State &state, const std::vector<std::string> &tokens);
std::string release(State &state, const std::vector<std::string> &tokens);

bool matches_zone(const Animal &animal, const std::string &zone);
std::vector<Animal> collect(const State &state, const std::string &zone);
std::string list_animals(State &state, const std::vector<std::string> &tokens);
int zone_count(const State &state, const std::string &zone);
int healthy_count(const State &state, int threshold);
int population(const State &state);

int wellness(const Animal &animal);
std::vector<Ranked> score_all(const State &state);
std::string top(State &state, const std::vector<std::string> &tokens);

int average(int total, int count);
std::string dominant_zone(const State &state);
std::string stats(State &state, const std::vector<std::string> &tokens);
