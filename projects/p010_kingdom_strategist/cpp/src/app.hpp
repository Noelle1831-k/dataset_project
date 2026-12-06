#ifndef APP_HPP
#define APP_HPP

#include <array>
#include <string>
#include <vector>

struct Kingdom {
    std::string kid;
    int gold = 0;
    int food = 0;
    int wood = 0;
    int stone = 0;
    std::array<int, 4> army{};
    std::array<int, 5> buildings{};
    int lands = 1;
    int terrain = 0;
    bool vassal = false;
};

struct Snapshot {
    int tick = 0;
    std::array<Kingdom, 6> kingdoms{};
};

struct App {
    std::array<Kingdom, 6> kingdoms{};
    int count = 0;
    int tick = 0;
    bool initialized = false;
    std::vector<Snapshot> history;
};

struct MarchResult {
    bool win = false;
    int lost = 0;
    int defender_lost = 0;
    int lands = 0;
};

struct StatsSummary {
    int mean = 0;
    int median = 0;
    int high = 0;
    int low = 0;
};

extern const int UNIT_ATK[4];
extern const int UNIT_COST[4][4];
extern const int BUILD_COST[5][4];
extern const int BUILD_SCORE[5];

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &value);
int unit_index(const std::string &name);
int building_index(const std::string &name);
bool is_quit(const std::vector<std::string> &tokens);

void reset_world(App &app, int gold, int food, int wood, int stone);
Kingdom *kingdom_by_id(App &app, const std::string &kid);
int army_total(const Kingdom &kingdom);
int building_total(const Kingdom &kingdom);
int resource_total(const Kingdom &kingdom);
int army_points(const Kingdom &kingdom);

int total_buildings(const Kingdom &kingdom);
int unit_capacity(const Kingdom &kingdom);
bool can_afford(const Kingdom &kingdom, const int costs[4], int count);
void pay(Kingdom &kingdom, const int costs[4], int count);
Kingdom *find_target(App &app, const std::string &kid);
int unit_headcount(const Kingdom &kingdom, int unit);

void snapshot(App &app);
bool undo(App &app);
void clear_history(App &app);
int history_depth(const App &app);

const char *do_build(App &app, int building, int count);
const char *do_train(App &app, int unit, int count);
void do_turn(App &app, int ticks);
const char *do_march(App &app, const std::string &kid, int unit, int count,
                     MarchResult &outcome);

int score(const Kingdom &kingdom);
std::vector<Kingdom *> order(App &app);

std::array<int, 4> player_army(const App &app);
std::vector<int> score_board(const App &app);
StatsSummary summary(const App &app);
std::vector<std::string> stats_lines(const App &app);

#endif
