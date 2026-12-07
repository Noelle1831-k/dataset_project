#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int MAX_ENTITIES = 128;
const int MAX_HISTORY = 1024;

struct Entity {
    std::string id;
    char kind;
    int x;
    int y;
    int hp;
    int atk;
    int gold;
    bool alive;
};

struct Game {
    bool inited;
    int width;
    int height;
    int hero_hp;
    int hero_max;
    int hero_atk;
    int pos_x;
    int pos_y;
    int gold;
    int turns;
    int kills;
    std::vector<Entity> entities;
};

struct App {
    Game game;
    std::vector<Game> history;
};

extern App app;

std::vector<std::string> split_line(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool in_range(int value, int low, int high);
bool valid_id(const std::string &token);
void emit_err(const char *code);

void reset_game(Game &game, int width, int height, int hp, int atk);
Entity *find_entity(Game &game, const std::string &id);
int count_alive(Game &game, char kind);
std::vector<Entity *> sorted_entities(Game &game, char kind, bool alive_only);

void push_history(App &app);
std::vector<std::string> run_undo(App &app, const std::vector<std::string> &tokens);

std::vector<std::string> add_entity(App &app, const std::vector<std::string> &tokens);
std::vector<std::string> move_hero(App &app, const std::vector<std::string> &tokens);
std::vector<std::string> attack_monster(App &app, const std::vector<std::string> &tokens);

long long threat_score(const Entity &entity);
std::vector<std::string> top_monsters(Game &game, int amount);

std::string format_entity(const Entity &entity);
std::vector<std::string> emit_entities(const std::vector<Entity *> &entities);
std::vector<std::string> run_query(Game &game, const std::vector<std::string> &tokens);

int median_of(std::vector<int> values);
std::vector<std::string> run_stats(Game &game);
