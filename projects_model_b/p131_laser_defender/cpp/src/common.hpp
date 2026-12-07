#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Exists, Limit };
struct Enemy { std::string ident; int hp = 0, max_hp = 0, armor = 0, lane = 0, speed = 0, distance = 0; };
struct State {
 std::string sector = "-"; int difficulty = 0; bool initialized = false; int tick = 0;
 int hull = 100, barrier = 0, charges = 0, laser = 1, shield_level = 1, score = 0;
 int kills = 0, breaches = 0, shots = 0, hits = 0, damage = 0, undo_ops = 0, total_spawned = 0;
 int total_removed = 0, deflects = 0, salvage = 0; bool game_over = false;
 std::list<Enemy> enemies;
};
struct LaneRow { int lane = 0, count = 0, nearest = -1, pressure = 0; };
struct Result { bool ok = true; std::string error; std::vector<std::string> lines; bool stop = false; };
struct Decoded { bool ok = false; int value = 0; std::string error; };
struct Registry {
 State &state; explicit Registry(State &target) : state(target) {}
 Enemy *get(const std::string &ident); Status add(const Enemy &enemy, std::string &error);
 bool remove(const std::string &ident, Enemy &removed); std::vector<Enemy *> ordered();
 std::vector<LaneRow> lane_rows();
};
struct Journal {
 std::vector<State> snapshots; std::vector<std::string> notes;
 void push(const State &state); int rollback(State &state, int count); void note(const std::string &text);
 std::vector<std::string> recent(int limit = 4);
};
State reset_state(const std::string &sector, int difficulty); State clone_state(const State &source);
Enemy make_enemy(const std::string &ident, int hp, int armor, int lane, int speed);
Enemy clone_enemy(const Enemy &source);
bool has_ident(const std::vector<Enemy> &enemies, const std::string &ident); bool active(const State &state);
std::vector<std::string> tokenize(const std::string &line); bool decode_int(const std::string &text, int low, int high, const std::string &label, Decoded &out);
bool valid_name(const std::string &text); bool need(const std::vector<std::string> &tokens, size_t count, const std::string &usage, std::string &error);
bool upper_word(const std::string &text, const std::vector<std::string> &allowed, std::string &word, std::string &error);
Result spawn(State &state, const std::string &ident, int hp, int armor, int lane, int speed);
Result fire(State &state, const std::string &ident, int power, bool focus);
Result shield(State &state, const std::string &mode, int amount);
Result tick(State &state, int count);
bool is_fragile(const Enemy &enemy); Enemy *nearest(State &state); std::vector<Enemy *> top_threat(State &state, int limit);
int median(std::vector<int> values);
std::string format_state(const State &state); std::string format_score(const State &state); std::string format_stats(State &state);
std::vector<std::string> format_lanes(const std::vector<LaneRow> &rows);
Result dispatch(State &state, Journal &journal, const std::vector<std::string> &tokens);
}
