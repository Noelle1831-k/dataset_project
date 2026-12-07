#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

enum StructureKind { KIND_HOUSE = 0, KIND_TEMPLE = 1, KIND_MARKET = 2 };

struct Item {
  int id;
  int kind;
  int level;
  int workers;
  bool active;
};

struct Snapshot {
  long long turn;
  long long gold;
  long long food;
  long long faith;
  int famine;
  int next_id;
  std::vector<Item> items;
};

struct State {
  bool init;
  long long turn;
  long long gold;
  long long food;
  long long faith;
  int famine;
  int next_id;
  std::vector<Item> items;
  std::vector<Snapshot> history;
};

struct Totals {
  int built;
  int active;
  long long level_sum;
  long long workers;
};

const long long MAX_RESOURCE = 1000000000LL;
const int HISTORY_LIMIT = 30;

std::vector<std::string> tokenize_line(const std::string &line);
bool parse_integer(const std::string &token, long long &out);
bool parse_uint(const std::string &token, long long low, long long high, long long &out);
int kind_from_token(const std::string &token);
const char *kind_name(int kind);

extern const int COST_GOLD[3];
extern const int COST_FAITH[3];

void reset_state(State &st, long long gold, long long food, long long faith);
Item *find_item(State &st, int id);
Item *add_item(State &st, int kind, int workers);
long long total_workers(const State &st);
void clamp_resource(long long &value);

void push_history(State &st);
void discard_last(State &st);
std::string undo_last(State &st);

std::string apply_build(State &st, int kind, int workers);
std::string apply_upgrade(State &st, int id);
std::string apply_raze(State &st, int id);
std::string apply_step(State &st, int ticks);
std::string dispatch_mutation(State &st, const std::string &verb, const std::vector<std::string> &tokens);

std::vector<Item> visible_items(const State &st, bool include_all);
std::vector<Item> sort_by_id(std::vector<Item> items);
std::vector<std::string> list_lines(const State &st, bool include_all);
int structure_score(const Item &item);

std::vector<std::string> top_k(const State &st, int k);
const Item *best_structure(const State &st, int &score);

void tick_income(State &st);
std::string top_line(const State &st);
Totals totals_of(const State &st);
long long mean_level(const State &st);
std::vector<std::string> stats_lines(const State &st);

#endif
