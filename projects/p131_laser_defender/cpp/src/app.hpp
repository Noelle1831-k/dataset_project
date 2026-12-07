#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_ENTITIES = 64;
const int MAX_HISTORY = 64;
const int SHIELD_CAP = 50;
const int LASER_CAP = 10;
const int MAX_COORD = 100;
const int MAX_STEP = 5;

struct Entity {
    std::string id;
    char kind;
    int x;
    int y;
    int hp;
    int max_hp;
    int threat;
};

struct Ship {
    int hull;
    int max_hull;
    int energy;
    int max_energy;
    int shield;
    int laser;
    int x;
    int y;
};

struct Snapshot {
    Ship ship;
    std::vector<Entity> entities;
    int tick;
    int score;
    int kills;
    int damage;
};

struct GameState {
    Ship ship;
    std::vector<Entity> entities;
    int tick;
    int score;
    int kills;
    int damage;
    std::vector<Snapshot> history;
};

struct FireResult {
    bool ok;
    std::string err;
    int damage;
    int hp;
    bool killed;
};

struct MoveResult {
    bool ok;
    std::string err;
    bool collected;
    std::string collected_id;
    int x;
    int y;
};

struct ThreatSummary {
    int total;
    int average;
    int median;
    int high;
    int maximum;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parse_bounded(const std::string &text, int low, int high, int &value);
bool parse_id(const std::string &text, std::string &value);
bool parse_kind(const std::string &text, char &value);
bool parse_coord(const std::string &text, int &value);
bool parse_step(const std::string &text, int &value);
}

namespace store {
GameState make_state(int hull, int energy, int shield_value, int laser);
int find_index(const GameState &state, const std::string &entity_id);
Entity *find_at(GameState &state, int x_value, int y_value);
bool add_entity(GameState &state, char kind, const std::string &id,
                int x_value, int y_value, int hp, int threat);
bool remove_index(GameState &state, int index);
int count_kind(const GameState &state, char kind);
bool ship_down(const GameState &state);
}

namespace history {
Snapshot capture(const GameState &state);
void push(GameState &state);
int depth(const GameState &state);
std::string undo(GameState &state, int amount);
}

namespace ranking {
int chebyshev(int x1, int y1, int x2, int y2);
std::vector<Entity> top_enemies(const GameState &state, int limit);
int nearest_enemy(const GameState &state);
ThreatSummary threat_summary(const GameState &state);
}

namespace analytics {
std::string state_line(const GameState &state);
std::string stats_line(const GameState &state);
}

namespace mutations {
GameState init_game(int hull, int energy, int shield_value, int laser);
std::string spawn(GameState &state, char kind, const std::string &entity_id,
                  int x_value, int y_value, int hp, int threat);
FireResult fire(GameState &state, const std::string &entity_id, int power);
MoveResult move(GameState &state, int dx, int dy);
std::string raise_shield(GameState &state, int amount);
}

namespace query {
std::vector<std::string> query_state(const GameState &state);
std::vector<std::string> query_list(const GameState &state);
std::vector<std::string> query_rank(const GameState &state);
std::vector<std::string> query_near(const GameState &state, int x_value,
                                    int y_value, int radius);
std::vector<std::string> query_stats(const GameState &state);
}

#endif
