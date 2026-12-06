#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_REST = 48;
const int MAX_DISH = 128;
const int MAX_MENU = 32;
const int MAX_LINE = 24;
const int MAX_QTY = 99;
const int MAX_INT = 2147483647;
const int UNDO_DEPTH = 40;

struct Restaurant {
  std::string id;
  std::string name;
  int eta;
};

struct Dish {
  std::string id;
  std::string rid;
  std::string name;
  int price;
  int prep;
  int cal;
  std::string tag;
};

struct Line {
  std::string did;
  int qty;
};

struct Menu {
  std::string id;
  std::string rid;
  std::vector<Line> lines;
  bool has_sched;
  std::string mode;
  long long slot;
  long long fee;
  long long tax;
  long long total;
  int prep;
  long long ready;
};

struct State {
  std::vector<Restaurant> rest;
  std::vector<Dish> dish;
  std::vector<Menu> menu;
};

using History = std::vector<State>;

struct RankRow {
  std::string rid;
  long long score;
  int n;
  long long avg;
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool validId(const std::string &text);
bool validName(const std::string &text);
bool validTag(const std::string &text);
bool validMode(const std::string &text);

Restaurant *findRest(State &st, const std::string &rid);
Dish *findDish(State &st, const std::string &did);
Menu *findMenu(State &st, const std::string &mid);
Line *findLine(Menu &menu, const std::string &did);
int menuItems(const Menu &menu);
long long menuSubtotal(State &st, const Menu &menu);
int dishCountOf(State &st, const std::string &rid);

std::string addRestaurant(State &st, History &hist, const std::vector<std::string> &args);
std::string addDish(State &st, History &hist, const std::vector<std::string> &args);
std::string menuAdd(State &st, History &hist, const std::vector<std::string> &args);
std::string menuDrop(State &st, History &hist, const std::vector<std::string> &args);
std::string schedule(State &st, History &hist, const std::vector<std::string> &args);

void pushHistory(State &st, History &hist);
int undoState(State &st, History &hist);
std::string undoCommand(State &st, History &hist, const std::vector<std::string> &args);

std::string renderMenu(State &st, Menu &menu);
std::vector<Dish *> dishesOfRest(State &st, const std::string &rid);
std::vector<Dish *> dishesWithTag(State &st, const std::string &rid, const std::string &tag);
std::string menuShowCommand(State &st, History &hist, const std::vector<std::string> &args);

std::vector<RankRow> scoreRows(State &st, const std::string &tag);
std::string rankCommand(State &st, History &hist, const std::vector<std::string> &args);
bool topRestaurant(State &st, std::string &rid, int &count);

std::string statsCommand(State &st, History &hist, const std::vector<std::string> &args);

std::string dispatch(State &st, History &hist, const std::string &cmd,
                     const std::vector<std::string> &args);

#endif
