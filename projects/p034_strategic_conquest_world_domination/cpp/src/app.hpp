#ifndef APP_HPP
#define APP_HPP
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

struct Region {
    int id;
    std::string name;
    std::string terrain;
    std::string owner;
    int troops;
    int defense;
    int income;
    std::vector<int> neighbors;
};

struct Faction {
    std::string name;
    int gold;
    int territories;
    int troops;
    int income;
};

struct Game {
    int scenario;
    int turn;
    int maxTurns;
    std::vector<Region> regions;
    std::vector<Faction> factions;
};

struct History {
    std::vector<Game> states;
};

struct MarchResult {
    int from;
    int to;
    std::string result;
    std::string owner;
    int troops;
    int attacker;
    int turn;
    std::string previous;
};

struct OwnerTotals {
    bool valid;
    std::string owner;
    int gold;
    int territories;
    int troops;
    int income;
    int defense;
    int score;
};

struct AiChoice {
    bool found;
    int priority;
    int sourceId;
    int targetId;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &value);
bool arg_count(const std::vector<std::string> &tokens, size_t expected);
bool owner_exists(const std::string &name);
bool valid_limit(const std::string &text, int low, int high, int &value);
std::string csv_ids(const std::vector<int> &values);

int terrain_bonus(const std::string &name);
Game new_game(int scenario);
Region *find_region(Game &game, int regionId);
Faction *get_faction(Game &game, const std::string &name);
std::vector<int> neighbor_ids(Game &game, int regionId);
void recount(Game &game);

bool battle(Game &game, Region &source, Region &target, int sent, std::string &previousOwner);
std::string march_text(const std::string &prefix, const MarchResult &payload);
std::string do_march(Game &game, int sourceId, int targetId, int sent, MarchResult &out);
std::string do_recruit(Game &game, int territoryId, int amount, int &newTroops, int &gold);
std::string do_fortify(Game &game, int territoryId, int points, int &newDefense, int &gold);
AiChoice choose_ai_move(Game &game, const std::string &owner);
std::vector<std::string> ai_phase(Game &game);
std::string do_step(Game &game, int &gained, std::vector<std::string> &aiLines);

History new_history();
void history_clear(History &history);
void history_push(History &history, const Game &game);
bool history_undo(History &history, Game &restored);
bool history_discard(History &history);
int history_size(const History &history);

std::string territory_line(const Region &region);
std::string faction_line(const Faction &faction);
void report_state(Game &game, const std::string &owner, std::vector<std::string> &lines);
bool report_territory(Game &game, int regionId, std::vector<std::string> &lines);
bool report_owner(Game &game, const std::string &owner, std::vector<std::string> &lines);
bool report_adjacent(Game &game, int regionId, std::vector<std::string> &lines);
std::vector<int> shortest_path(Game &game, int startId, int endId);
std::string report_path(Game &game, int startId, int endId);

OwnerTotals owner_totals(Game &game, const std::string &owner);
std::vector<OwnerTotals> ranked_owners(Game &game);
std::vector<std::string> ranking_lines(Game &game, int limit);
std::string score_line(Game &game, const std::string &owner);

int median(std::vector<int> values);
std::string global_stats(Game &game);
std::string evaluation_line(Game &game, const std::string &owner);

#endif
