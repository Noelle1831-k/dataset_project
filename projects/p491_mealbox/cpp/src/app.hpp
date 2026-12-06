#ifndef MEALBOX_APP_HPP
#define MEALBOX_APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_ID = 999999;
const int MAX_PREP = 1440;
const int MAX_PRICE = 500000;
const int MAX_CALS = 5000;
const int MAX_DAY = 6;
const int NAME_LIMIT = 24;
const long long INT_LIMIT = 1000000000000LL;

const int MAX_DISHES = 1024;
const int MAX_BOXES = 1024;
const int MAX_PICKS = 4;
const int MAX_HISTORY = 2048;

const int STATUS_OPEN = 0;
const int STATUS_CONFIRMED = 1;
const int STATUS_CANCELLED = 2;

const int RANK_MIN = 1;
const int RANK_MAX = 1000;

struct Dish {
  int id;
  std::string restaurant;
  int prep;
  int price;
  int cals;
};

struct Box {
  int id;
  std::string user;
  int day;
  int status;
  std::vector<int> picks;
  long long total;
  long long subtotal;
  int prep;
  int slot;
};

struct Frame {
  std::string kind;
  int a;
  int b;
  int index;
  int prev_status;
  long long prev_subtotal;
  long long prev_total;
  int prev_slot;
};

struct State {
  std::vector<Dish> dishes;
  std::vector<Box> boxes;
  std::vector<Frame> history;
};

bool parse_int_token(const std::string &tok, long long &out);
bool is_valid_name(const std::string &tok);
bool in_range(long long value, long long low, long long high);
std::vector<std::string> split_command(const std::string &line);
bool check_arity(const std::vector<std::string> &toks, std::size_t expected);

void init_state(State &state);
Dish *find_dish(State &state, long long dish_id);
Box *find_box(State &state, long long box_id);
const char *status_name(int status);
int pick_index(const Box &box, long long dish_id);
bool remove_dish(State &state, long long dish_id);
bool remove_box(State &state, long long box_id);
bool dish_capacity(const State &state);
bool box_capacity(const State &state);
Box make_box(long long box_id, const std::string &user, long long day);

std::string add_dish(State &state, const std::vector<std::string> &toks);
std::string add_box(State &state, const std::vector<std::string> &toks);
std::string pick_dish(State &state, const std::vector<std::string> &toks);
std::string drop_dish(State &state, const std::vector<std::string> &toks);
std::string confirm_box(State &state, const std::vector<std::string> &toks);
std::string cancel_box(State &state, const std::vector<std::string> &toks);

void record_frame(State &state, const Frame &frame);
std::size_t stack_depth(const State &state);
std::string undo_last(State &state);

int resolve_status(const std::string &tok);
void status_counts(const State &state, int counts[3]);
std::vector<const Box *> select_boxes(const State &state, int status);
std::vector<std::string> list_rows(const State &state, int status);
long long box_pick_total(const State &state, int status);

std::vector<const Box *> confirmed_boxes(const State &state);
std::vector<std::string> rank_confirmed(const State &state, int limit);
void slot_load(const State &state, int slots[7]);

long long confirmed_revenue(const State &state);
long long average_ticket(long long revenue, int confirmed);
int top_dish_id(const State &state);
void slot_histogram(const State &state, int slots[7]);
std::vector<std::string> summary_lines(const State &state);

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &toks);

#endif
