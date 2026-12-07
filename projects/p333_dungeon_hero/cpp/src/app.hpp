#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace dungeon {

const int MAX_ID_LEN = 16;
const int MAX_ROOMS = 128;
const int MAX_LINKS = 16;
const int MAX_HISTORY = 128;

struct Room {
    std::string id;
    int depth;
    int ehp;
    int emax;
    int eatk;
    int gold;
    int key;
    int hidden;
    int cleared;
    std::vector<std::string> links;
};

struct Hero {
    int maxhp;
    int hp;
    int atk;
    int def;
    int gold;
    int keys;
    int potions;
    int alive;
    std::string room;
};

struct Snapshot {
    Hero hero;
    std::map<std::string, Room> rooms;
};

struct State {
    Hero hero;
    bool has_hero;
    std::map<std::string, Room> rooms;
    std::vector<Snapshot> history;
};

std::vector<std::string> split_tokens(const std::string &line);
std::string upper_text(const std::string &text);
bool parse_int(const std::string &text, int &out);
bool in_range(const std::string &text, int low, int high, int &out);
bool valid_id(const std::string &text);

State new_state();
Hero make_hero(int maxhp, int atk, int defense, int potions);
Room make_room(const std::string &rid, int depth, int ehp, int eatk, int gold, int key, int hidden);
Snapshot clone_state(const State &state);
void restore_state(State &state, const Snapshot &snap);
Room *find_room(State &state, const std::string &rid);
bool room_exists(State &state, const std::string &rid);
std::vector<std::string> all_ids(State &state);
bool can_add_room(State &state);
void add_room(State &state, const Room &room);
bool remove_room(State &state, const std::string &rid);
bool linked(const Room &room, const std::string &rid);
void link_rooms(State &state, const std::string &left, const std::string &right);
bool link_capacity_ok(State &state, const std::string &rid);

void history_push(State &state);
int history_undo(State &state, int steps);
int history_depth(State &state);

std::string fail(const std::string &code);
void loot_room(Hero &hero, Room &room);
std::string run_room(State &state, const std::vector<std::string> &args);
std::string move_hero(State &state, const std::vector<std::string> &args);
std::string fight(State &state, const std::vector<std::string> &args);

std::string format_room(const Room &room);
std::string state_line(const State &state);
std::string run_query(State &state, const std::vector<std::string> &args);

int score_room(const Room &room);
std::vector<std::pair<std::string, int> > ranked_ids(State &state);
std::string top_line(State &state, int limit);

int lower_median(std::vector<int> values);
std::string stats_line(State &state);

}

#endif
