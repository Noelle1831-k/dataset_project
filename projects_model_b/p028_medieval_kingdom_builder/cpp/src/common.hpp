#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using ArgMap = std::map<std::string, std::string>;
using StanceMap = std::map<std::string, int>;

constexpr int MAX_LEVEL = 5;
constexpr int MAX_STRUCTURES = 40;
constexpr int MAX_TREATIES = 32;
constexpr int MAX_TURNS = 50;
constexpr int MAX_POP = 999;
constexpr int MAX_ARMY = 9999;
constexpr int RESOURCE_CAP = 999999;
constexpr int JOURNAL_LIMIT = 64;
constexpr i64 MAX_ARG_VALUE = 1000000000;

extern const char* const TYPE_NAMES[5];
extern const i64 COST_GOLD[5];
extern const i64 COST_WOOD[5];
extern const i64 COST_STONE[5];
extern const i64 SCORE_PER_LEVEL[5];
extern const i64 DEFENSE_PER_LEVEL[5];
extern const char* const STANCE_NAMES[3];

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Stance { Neutral = 0, War = 1, Ally = 2 };

struct Cost {
  i64 gold;
  i64 wood;
  i64 stone;
};

struct Structure {
  i64 sid;
  int kind;
  i64 level;
};

struct Kingdom {
  bool initialized = false;
  i64 turn = 0;
  i64 gold = 0;
  i64 food = 0;
  i64 wood = 0;
  i64 stone = 0;
  i64 pop = 0;
  i64 army = 0;
  i64 next_id = 1;
  i64 wins = 0;
  i64 losses = 0;
  i64 famines = 0;
  std::vector<Structure> structures;
  StanceMap treaties;
  i64 defense() const;
  i64 score() const;
};

struct ParsedLine {
  std::string verb;
  ArgMap pairs;
  std::string error;
};

struct Summary {
  i64 matched = 0;
  i64 total_score = 0;
  i64 mean_level_x10 = 0;
  i64 median_score = 0;
  i64 max_score = 0;
};

std::vector<std::string> split_ws(const std::string& line);
bool is_blank(const std::string& line);
bool decode_int(const std::string& raw, i64& out);
ParsedLine parse_line(const std::string& line);
bool int_arg(const ArgMap& pairs, const std::string& key, i64& out, std::string& error);
bool opt_int_arg(const ArgMap& pairs, const std::string& key, i64& out, std::string& error);
bool word_arg(const ArgMap& pairs, const std::string& key, std::string& out,
              std::string& error, std::size_t max_len = 16);

i64 clamp_i64(i64 value, i64 low, i64 high);
Cost build_cost(int kind);
Cost upgrade_cost(int kind, i64 level);
i64 faction_hash(const std::string& name);
bool type_index(const std::string& name, int& out);
bool stance_index(const std::string& name, int& out);
const char* kind_name(int kind);
const char* stance_name(int value);
i64 ally_count(const StanceMap& treaties);

class Registry {
 public:
  explicit Registry(Kingdom& realm);
  i64 count() const;
  bool full() const;
  Structure* add(int kind);
  Structure* find(i64 sid);
  i64 level_sum(int kind) const;
  bool affordable(const Cost& cost) const;
  void pay(const Cost& cost);

 private:
  Kingdom& realm_;
};

struct JournalLog {
  std::deque<Kingdom> entries;
  std::size_t limit = JOURNAL_LIMIT;
  void record(const Kingdom& realm);
  std::size_t size() const;
  bool restore(i64 steps, Kingdom& out);
  void clear();
};

std::vector<Structure> filter_structures(const std::vector<Structure>& items, int kind,
                                         i64 minlevel);
std::vector<Structure> sort_structures(std::vector<Structure> items, const std::string& mode);
std::vector<Structure> top_k(const std::vector<Structure>& items, i64 limit);
bool valid_sort(const std::string& mode);

std::string format_state(const Kingdom& realm);
Summary summarize(const std::vector<Structure>& items);
std::string format_header(const Summary& summary, std::size_t shown);
std::string format_row(const Structure& item);

class Engine {
 public:
  Engine() = default;
  Status init(const ArgMap& pairs);
  Status build(const ArgMap& pairs);
  Status upgrade(const ArgMap& pairs);
  Status tick(const ArgMap& pairs);
  Status diplomacy(const ArgMap& pairs);
  Status march(const ArgMap& pairs);
  Status rollback(const ArgMap& pairs);
  void advance_one();
  Kingdom realm;
  JournalLog journal;

 private:
  Status fail(const std::string& code);
  bool ready();
  void emit(const std::string& line);
  static bool only_keys(const ArgMap& pairs, std::initializer_list<const char*> keys);
};

}  // namespace engine

#endif
