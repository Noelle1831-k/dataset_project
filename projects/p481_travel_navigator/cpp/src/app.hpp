#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

constexpr int MAX_ID = 1000000;
constexpr int MAX_MINUTES = 100000;
constexpr int MAX_PHONE = 999999999;
constexpr int MAX_PLACES = 1024;
constexpr int MAX_ROUTES = 8192;
constexpr int HISTORY_CAP = 256;
constexpr long long INF_DIST = 1LL << 60;

struct Place {
  int pid;
  std::string name;
  std::string category;
  int landmark;
  int contact;
};

struct Route {
  int rid;
  int src;
  int dst;
  int minutes;
  std::string mode;
};

struct UndoEntry {
  std::string kind;
  int pid;
  int value;
  Place place;
  std::vector<Route> routes;
};

struct Store {
  std::map<int, Place> places;
  std::map<int, Route> routes;
  std::vector<UndoEntry> history;
  int next_rid;

  Store();
  int place_count() const;
  int route_count() const;
  bool has_place(int pid) const;
  const Place *get_place(int pid) const;
  Place *get_place(int pid);
  void add_place(const Place &place);
  void remove_place(int pid);
  Route add_route(int src, int dst, int minutes, const std::string &mode);
  std::vector<Route> incident_routes(int pid) const;
  int degree(int pid) const;
  int landmark_count() const;
  int contact_count() const;
  bool extra_place() const;
  bool extra_route() const;
};

struct Graph {
  std::map<int, long long> dist;
  std::map<int, int> hops;
  std::map<int, int> prev;
};

std::vector<std::string> split_line(const std::string &line);
bool parse_int(const std::string &token, long long lo, long long hi, long long *out);
bool parse_id(const std::string &token, int *out);
bool parse_word(const std::string &token, std::string *out);
std::string parse_category(const std::string &token);
std::string parse_mode(const std::string &token);
bool parse_flag(const std::string &token, int *out);
bool parse_phone(const std::string &token, int *out);

std::string add_place(Store &store, int pid, const std::string &name, const std::string &category);
std::string add_route(Store &store, int src, int dst, int minutes, const std::string &mode);
std::string del_place(Store &store, int pid);
std::string mark(Store &store, int pid, int flag);
std::string contact(Store &store, int pid, int phone);

void record(Store &store, const UndoEntry &entry);
std::string undo(Store &store);

std::map<int, std::vector<std::pair<int, int>>> build_adjacency(const Store &store);
Graph shortest_paths(const Store &store, int start);
std::string format_route(Store &store, int src, int dst);
std::string format_nearby(Store &store, int pid, int k);

std::map<int, int> reachable_counts(Store &store);
std::string format_rank(Store &store, int limit);

int component_count(const Store &store);
int mean_minutes(const Store &store);
std::string format_stats(const Store &store);
