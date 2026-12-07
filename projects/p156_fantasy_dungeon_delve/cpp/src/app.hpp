#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

constexpr int STATUS_UNEXPLORED = 0;
constexpr int STATUS_CLEARED = 1;
constexpr int STATUS_FAILED = 2;
constexpr int HISTORY_LIMIT = 1024;

struct Room {
    std::string id;
    int depth = 0;
    int threat = 0;
    int reward = 0;
    int status = STATUS_UNEXPLORED;
};

struct Action {
    std::string kind;
    std::string id;
    int threat = 0;
    int reward = 0;
    int status = STATUS_UNEXPLORED;
    int gold = 0;
    int hp = 0;
    int dead = 0;
    Room room;
};

struct Game {
    bool ready = false;
    int gold = 0;
    int hp = 0;
    int capacity = 0;
    bool dead = false;
    std::vector<Room> rooms;
    std::vector<Action> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool is_identifier(const std::string &text);
bool in_range(long long value, long long low, long long high);
bool valid_status(const std::string &text);
const char *status_name(int status);

Game new_game();
void reset_game(Game &game, int gold, int hp, int capacity);
Room *find_room(Game &game, const std::string &id);
bool insert_room(Game &game, const Room &room);
bool remove_room(Game &game, const std::string &id, Room &removed);
int count_status(const Game &game, int status);

bool can_record(const Game &game);
void record_add(Game &game, const std::string &id);
void record_update(Game &game, const Room &room);
void record_remove(Game &game, const Room &room);
void record_delve(Game &game, const Room &room, int gold, int hp, bool dead);
std::string undo(Game &game);

std::string add_room(Game &game, const std::string &id, int depth, int threat, int reward);
std::string update_room(Game &game, const std::string &id, int threat, int reward);
std::string remove_room_command(Game &game, const std::string &id);
std::string delve(Game &game, const std::string &id, long long power);

std::vector<std::string> query_rooms(Game &game, const std::vector<std::string> &args);
std::vector<std::string> rank_rooms(Game &game, int limit);
std::string build_stats(Game &game);

#endif
