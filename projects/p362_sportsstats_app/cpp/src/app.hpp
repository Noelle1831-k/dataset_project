#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_PLAYERS = 100;
const int MAX_RECORDS = 40;
const int MAX_IDENT_LEN = 16;
const int NUM_MIN = -1000000000;
const int NUM_MAX = 1000000000;
const int UNDO_LIMIT = 50;

struct Record {
  int match;
  int points;
  int minutes;
  int assists;
};

struct Player {
  int id;
  std::string name;
  std::string team;
  std::string role;
  std::map<int, Record> recs;
};

struct Store {
  std::map<int, Player> players;
};

struct Snapshot {
  std::string action;
  Store state;
};

struct History {
  std::vector<Snapshot> stack;
  std::size_t limit;
};

struct Totals {
  int points;
  int minutes;
  int assists;
  int eff;
};

std::vector<std::string> split_fields(const std::string &line);
bool parse_int(const std::string &token, int lo, int hi, int &out);
bool valid_ident(const std::string &token);

Store new_store();
Player *find_player(Store &state, int pid);
std::string add_error(Store &state, int pid);
void add_player(Store &state, int pid, const std::string &name,
                const std::string &team, const std::string &role);
bool remove_player(Store &state, int pid);
std::string record_error(Store &state, int pid, int mid);
void put_record(Store &state, int pid, int mid, int points, int minutes, int assists);
std::vector<int> player_ids(const Store &state, bool filtered, const std::string &team);

History new_history();
void push_snapshot(History &hist, const Store &state, const std::string &action);
std::string undo_snapshot(History &hist, Store &state);

std::vector<std::string> cmd_add(Store &state, History &hist,
                                 const std::vector<std::string> &fields);
std::vector<std::string> cmd_record(Store &state, History &hist,
                                    const std::vector<std::string> &fields);
std::vector<std::string> cmd_del(Store &state, History &hist,
                                 const std::vector<std::string> &fields);

std::vector<std::string> cmd_show(const Store &state,
                                  const std::vector<std::string> &fields);
std::vector<std::string> cmd_list(const Store &state,
                                  const std::vector<std::string> &fields);

Totals player_totals(const Player &player);
std::vector<std::string> cmd_rank(const Store &state,
                                  const std::vector<std::string> &fields);
std::vector<std::string> cmd_stats(const Store &state,
                                   const std::vector<std::string> &fields);

#endif
