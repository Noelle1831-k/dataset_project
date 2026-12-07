#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

enum { BODY_COUNT = 11, MAX_SHIPS = 40, HULL_CAP = 100, HISTORY_CAP = 200 };

struct Body {
  const char *code;
  const char *kind;
  int dist;
  int sci;
  const char *parent;
  int hazard;
};

struct Ship {
  std::string id;
  int fuel;
  int hull;
  int pos;
  int science;
  int scans;
  bool lost;
  int visited[BODY_COUNT];
  int scanned[BODY_COUNT];
};

struct Store {
  Ship ships[MAX_SHIPS];
  int count;
};

struct History {
  std::vector<Store> snaps;
};

extern const Body BODIES[BODY_COUNT];

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, long long &out);
bool parse_range(const std::string &text, int low, int high, int &out);
bool valid_id(const std::string &text);
bool parse_command(const std::string &line, std::string &name, std::vector<std::string> &args);

Store new_store();
int find_body(const std::string &code);
int travel_cost(int from_idx, int to_idx);
Ship *find_ship(Store &st, const std::string &id);
const Ship *find_ship(const Store &st, const std::string &id);
bool add_ship(Store &st, const std::string &id, int fuel, int hull);
const char *status_text(const Ship &ship);

void push(History &log, const Store &current);
int depth(const History &log);
void restore(Store &current, const Store &snapshot);
std::string op_undo(Store &current, History &log, const std::vector<std::string> &args);

std::string op_init(Store &st, History &log, const std::vector<std::string> &args);
std::string op_visit(Store &st, History &log, const std::vector<std::string> &args);
std::string op_scan(Store &st, History &log, const std::vector<std::string> &args);
std::string op_repair(Store &st, History &log, const std::vector<std::string> &args);

int ship_score(const Ship &ship);
int median_of(const std::vector<int> &values);
std::string op_report(const Store &st, const std::vector<std::string> &args);
std::string op_stats(const Store &st, const std::vector<std::string> &args);

std::vector<int> body_order();
bool matches(const std::string &mode, int body_idx, const Ship &ship);
std::string body_line(int body_idx, const Ship &ship);
std::string op_catalog(const Store &st, const std::vector<std::string> &args);

std::vector<Ship> ranked_ships(const Store &st);
std::string op_rank(const Store &st, const std::vector<std::string> &args);

#endif
