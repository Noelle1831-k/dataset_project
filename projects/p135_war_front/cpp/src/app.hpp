#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

constexpr int SECTOR_COUNT = 5;
constexpr int MAX_HISTORY = 200;
constexpr int MAX_GOLD = 1000000;
constexpr int MAX_SUPPLY = 1000000;
constexpr int MAX_ENEMY = 999;

struct Sector {
    int id;
    int enemy;
    int own;
};

struct Snapshot {
    int gold;
    int supply;
    int turn;
    int reserve;
    std::vector<Sector> sectors;
};

struct World {
    bool initialized;
    int gold;
    int supply;
    int turn;
    int turnLimit;
    int reserve;
    std::vector<Sector> sectors;
    std::vector<Snapshot> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &out);
bool parse_args(const std::vector<std::string> &tokens, int count, std::vector<int> &out);
bool in_range(int value, int low, int high);
int clamp_int(int value, int low, int high);

World make_world();
void init_store(World &world, int gold, int supply, int turnLimit);
Sector *sector_at(World &world, int sid);
int total_own(const World &world);
int total_enemy(const World &world);
int controlled_count(const World &world);
std::string status_of(const Sector &sec);
int power_of(const Sector &sec);
int threat_of(const Sector &sec);

Snapshot capture(const World &world);
void apply(World &world, const Snapshot &snap);
int record(World &world);
bool undo(World &world, int &depth, int &turn);

std::string recruit(World &world, int n);
std::string deploy(World &world, int sid, int troops);
void resolve_sector(Sector &sec);
void apply_upkeep(World &world);
std::string step(World &world);

std::vector<const Sector *> ranked_sectors(const World &world);
std::vector<std::string> top_lines(const World &world, int k);
std::vector<std::string> state_lines(const World &world);
std::vector<std::string> sector_lines(const World &world, int sid);
std::vector<std::string> query_lines(World &world, const std::string &kind, int value);
std::vector<std::string> stats_lines(const World &world);

#endif
