#ifndef STRATEGIC_COMMON_HPP
#define STRATEGIC_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
  Ok, BadArg, NotFound, Empty, Range, Type, Value, Key, Missing,
  Syntax, Duplicate, Troops, Gold, Capacity, Owned, Cmd, NoInit, Internal
};

struct Territory {
  int tid = 0;
  std::string terrain = "plain";
  i64 value = 0;
  i64 defense = 0;
  int owner = 0;
};

struct Empire {
  i64 gold = 0;
  i64 troops = 0;
  i64 capacity = 10000;
  i64 turn = 0;
  i64 captured = 0;
};

struct FieldMap {
  std::map<std::string, std::string> values;
};

struct Frame {
  std::vector<Territory> world;
  Empire empire;
};

struct OwnedSummary {
  i64 owned = 0;
  i64 value = 0;
  i64 power = 0;
  i64 average = 0;
};

const int MAX_REGIONS = 60;
const int MAX_FRAMES = 128;
const i64 MAX_GOLD = 1000000000LL;
const i64 MAX_TROOPS = 100000LL;
const i64 RECRUIT_COST = 3;

Status decode_line(const std::string &line, std::string &command, FieldMap &fields);
Status int_field(const FieldMap &fields, const std::string &key, i64 fallback,
                 i64 low, i64 high, i64 &value);
Status enum_field(const FieldMap &fields, const std::string &key,
                  const std::string &fallback,
                  const std::vector<std::string> &allowed, std::string &value);

i64 terrain_bp(const std::string &terrain);
i64 territory_power(const Territory &territory);
std::string owner_name(int owner);
std::vector<Territory> make_world(int regions);
Territory clone_territory(const Territory &territory);
std::string territory_token(const Territory &territory);

class Registry {
 public:
  void reset(int regions);
  Territory *get(int tid);
  const Territory *get(int tid) const;
  std::vector<Territory> all() const;
  std::vector<Territory> owned() const;
  int count() const;
  int owned_count() const;
  i64 total_value(int owner = -1) const;
  i64 total_power(int owner = -1) const;
  std::vector<Territory> snapshot() const;
  void restore(const std::vector<Territory> &frame);

 private:
  std::map<int, Territory> items_;
};

class Journal {
 public:
  void clear();
  bool empty() const;
  bool full() const;
  int size() const;
  void record(const Frame &frame);
  Status rewind(int steps, Frame &frame);

 private:
  std::deque<Frame> frames_;
};

class OperationEngine {
 public:
  OperationEngine(Registry &registry, Journal &journal);
  Status init(const FieldMap &fields, std::vector<std::string> &out);
  Status march(const FieldMap &fields, std::vector<std::string> &out);
  Status recruit(const FieldMap &fields, std::vector<std::string> &out);
  Status rollback(const FieldMap &fields, std::vector<std::string> &out);
  bool ready() const;
  const Empire &empire() const;
  Registry &registry();

 private:
  Frame capture() const;

  Registry &registry_;
  Journal &journal_;
  Empire empire_;
  bool ready_ = false;
};

Status filter_regions(const Registry &registry, const FieldMap &fields,
                      std::vector<Territory> &rows);
std::vector<Territory> leaderboard(const Registry &registry, int limit);
std::vector<std::string> filter_lines(const std::vector<Territory> &rows);

OwnedSummary owned_summary(const Registry &registry);
std::vector<std::string> report_lines(const Registry &registry, const Empire &empire);
std::string status_code(Status status);
}  // namespace engine
#endif
