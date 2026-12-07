#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

namespace app {

constexpr int MAX_ROOMS = 1000;
constexpr int MAX_HISTORY = 512;
constexpr int MAX_NAME = 16;
constexpr int HOT_BPS = 9000;

inline const std::string ERR_ARG = "ERR ARG";
inline const std::string ERR_ID = "ERR ID";
inline const std::string ERR_RANGE = "ERR RANGE";
inline const std::string ERR_DUP = "ERR DUP";
inline const std::string ERR_NOTFOUND = "ERR NOTFOUND";
inline const std::string ERR_CAP = "ERR CAP";
inline const std::string ERR_FULL = "ERR FULL";
inline const std::string ERR_EMPTY = "ERR EMPTY";
inline const std::string ERR_CMD = "ERR CMD";
inline const std::string QUIT_TOKEN = "__QUIT__";

struct Room {
  std::string id;
  std::string zone;
  int capacity = 0;
  int area = 0;
  int occupancy = 0;
  int bps() const;
  int idle() const;
};

struct Snapshot {
  std::string id;
  std::string zone;
  int capacity = 0;
  int area = 0;
  int occupancy = 0;
};

struct Entry {
  std::string op;
  Snapshot room;
  int previous = 0;
};

struct Totals {
  int occupancy = 0;
  int capacity = 0;
  int bps = 0;
};

class Store {
 public:
  int size() const;
  bool has(const std::string &id) const;
  Room *get(const std::string &id);
  bool full() const;
  bool insert(const Room &room);
  bool drop(const std::string &id);
  std::vector<Room> rooms() const;
  Snapshot snapshot(const std::string &id) const;
  bool restore(const Snapshot &snap);

 private:
  std::map<std::string, Room> index;
};

class History {
 public:
  int depth() const;
  void push(const std::string &op, const Snapshot &snap, int previous);
  bool pop(Entry &out);

 private:
  std::vector<Entry> records;
};

std::string trim(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool valid_name(const std::string &text);
bool parse_int(const std::string &text, int low, int high, int &out);
std::string parse_room_args(const std::vector<std::string> &parts, Room &room);
std::string parse_occ_args(const std::vector<std::string> &parts, std::string &id, int &occupants);
std::string parse_id_args(const std::vector<std::string> &parts, int expect, std::string &id);

std::string add_room(Store &store, History &journal, const std::vector<std::string> &parts);
std::string set_occupancy(Store &store, History &journal, const std::vector<std::string> &parts);
std::string delete_room(Store &store, History &journal, const std::vector<std::string> &parts);
std::string undo_line(History &journal, Store &store);

Totals aggregate(const std::vector<Room> &rooms);
std::vector<Room> zone_rooms(const Store &store, const std::string &zone);
std::string scope_line(const Store &store, const std::vector<std::string> &parts);
std::string over_rooms(const Store &store, const std::vector<std::string> &parts);
std::string zone_line(const Store &store, const std::vector<std::string> &parts);

std::string rank_line(const Store &store, const std::vector<std::string> &parts);

int median_occupancy(const std::vector<Room> &rooms);
int hot_count(const std::vector<Room> &rooms);
int total_area(const std::vector<Room> &rooms);
std::string stats_line(const Store &store);

std::string handle(Store &store, History &journal, const std::string &line);

}  // namespace app

#endif
