#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

constexpr int MAX_ANIMALS = 64;
constexpr int MAX_HISTORY = 128;

struct Animal {
    std::string id;
    std::string species;
    std::string habitat;
    int rarity;
    int points;
    int tracked;
    int distance;
    int photos;
    int best_quality;
    int score;
};

struct Snapshot {
    std::string terrain;
    int day;
    int water;
    int supplies;
    std::vector<Animal> animals;
};

struct Engine {
    bool initialized;
    std::string terrain;
    int day;
    int water;
    int supplies;
    std::vector<Animal> animals;
    std::vector<Snapshot> history;
};

Engine new_engine();
void reset_state(Engine &engine);
int animal_count(const Engine &engine);
Animal *find_animal(Engine &engine, const std::string &id);
const Animal *find_animal(const Engine &engine, const std::string &id);
void add_animal(Engine &engine, const Animal &animal);
bool remove_animal(Engine &engine, const std::string &id);
std::vector<Animal> sorted_animals(const Engine &engine);
int tracked_count(const Engine &engine);
int total_score(const Engine &engine);
Snapshot clone_snapshot(const Engine &engine);
void restore_snapshot(Engine &engine, const Snapshot &snap);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool in_range(int value, int low, int high);
bool valid_terrain(const std::string &token);
bool valid_word(const std::string &token, int max_len, bool dash);

std::string cmd_init(Engine &engine, const std::vector<std::string> &tokens);
std::string cmd_add(Engine &engine, const std::vector<std::string> &tokens);
std::string cmd_track(Engine &engine, const std::vector<std::string> &tokens);
std::string cmd_photo(Engine &engine, const std::vector<std::string> &tokens);
std::string cmd_remove(Engine &engine, const std::vector<std::string> &tokens);

void push_snapshot(Engine &engine);
int history_depth(const Engine &engine);
std::string cmd_undo(Engine &engine, const std::vector<std::string> &tokens);

std::string format_animal(const Animal &animal);
std::string query_state(const Engine &engine);
std::string query_list(const Engine &engine, const std::string &habitat, const std::string &mode);
std::string query_rank(const Engine &engine, int limit);
std::string cmd_query(Engine &engine, const std::vector<std::string> &tokens);

std::vector<Animal> rank_animals(const Engine &engine, int limit);
int best_score(const Engine &engine);

int median_value(std::vector<int> scores);
std::string common_habitat(const Engine &engine);
std::string cmd_stats(const Engine &engine);

#endif
