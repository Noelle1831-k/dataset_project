#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr int kMinDepth = 1;
constexpr int kMaxDepth = 12;
constexpr i64 kMaxGold = 1000;
constexpr i64 kMaxPower = 1000;
constexpr i64 kMaxThreat = 100;
constexpr i64 kMaxReward = 100;
constexpr std::size_t kIdMaxLen = 16;
constexpr std::size_t kJournalLimit = 32;
constexpr i64 kBalanceLow = 3500;
constexpr i64 kBalanceHigh = 6500;
constexpr i64 kAlertThreat = 60;

constexpr const char *kTagTrap = "TRAP";
constexpr const char *kTagPuzzle = "PUZZLE";
constexpr const char *kTagMonster = "MONSTER";

struct Room {
  bool filled;
  std::string kind;
  i64 threat;
  i64 reward;
  Room() : filled(false), threat(0), reward(0) {}
};

struct Snapshot {
  std::vector<Room> rooms;
  i64 runs = 0;
  i64 lastScore = 0;
  std::string lastOutcome;
  i64 totalCleared = 0;
};

struct Dungeon {
  std::string ident;
  int depth;
  i64 gold;
  std::vector<Room> rooms;
  i64 runs = 0;
  i64 lastScore = 0;
  std::string lastOutcome;
  i64 totalCleared = 0;

  Dungeon(const std::string &name, int slots, i64 reserve);
  i64 filledCount() const;
  Snapshot snapshot() const;
  void restore(const Snapshot &snap);
};

struct JournalEntry {
  i64 seq = 0;
  std::string op;
  Snapshot snap;
};

struct Rollup {
  i64 depth = 0;
  i64 filled = 0;
  i64 threatSum = 0;
  i64 rewardSum = 0;
  i64 threatAvg = 0;
  i64 rewardAvg = 0;
};

using RoomRef = std::pair<int, const Room *>;

std::vector<std::string> lex_split(const std::string &line);
std::string lex_command(const std::vector<std::string> &tokens);
bool lex_parse_int(const std::string &token, i64 &out);
bool lex_in_range(i64 value, i64 low, i64 high);
bool lex_valid_id(const std::string &token);
std::string lex_kind(const std::string &token);

bool dom_is_kind(const std::string &kind);
i64 dom_effective_threat(const Room &room);

std::vector<RoomRef> srch_room_scan(const Dungeon &dungeon);
std::vector<RoomRef> srch_filled(const Dungeon &dungeon);
bool srch_meets(const Room &room, i64 minThreat, i64 maxReward);
std::vector<RoomRef> srch_filter(const Dungeon &dungeon, i64 minThreat, i64 maxReward);
std::vector<RoomRef> srch_top(const Dungeon &dungeon, i64 limit);

Rollup met_rollup(const Dungeon &dungeon);
i64 met_balance_bp(i64 threatSum, i64 rewardSum);
i64 met_risky(const Dungeon &dungeon, i64 threshold);
i64 met_mean(const std::vector<i64> &scores);
i64 met_median(std::vector<i64> scores);
std::string met_fmt_state(const Dungeon &dungeon);
std::string met_fmt_stats(i64 dungeons, i64 runs, i64 cleared, const std::string &best,
                          i64 bestScore, i64 mean, i64 median);

class Journal {
 public:
  void record(const std::string &ident, const std::string &op, const Snapshot &snap);
  bool pop(const std::string &ident, JournalEntry &out);
  i64 size(const std::string &ident) const;
  std::vector<JournalEntry> listing(const std::string &ident) const;

 private:
  std::unordered_map<std::string, std::vector<JournalEntry>> stacks_;
  i64 counter_ = 0;
};

class Registry {
 public:
  bool exists(const std::string &ident) const;
  Dungeon *find(const std::string &ident);
  const Dungeon *find(const std::string &ident) const;
  bool add(const std::string &ident, int depth, i64 gold);
  i64 count() const;
  std::vector<const Dungeon *> all() const;
  i64 sumRuns() const;
  i64 sumCleared() const;
  const Dungeon *leader() const;
  std::vector<const Dungeon *> scored() const;

 private:
  std::unordered_map<std::string, Dungeon> items_;
  std::vector<std::string> order_;
};

class Engine {
 public:
  std::vector<std::string> op_init(const std::vector<std::string> &tokens);
  std::vector<std::string> op_place(const std::vector<std::string> &tokens);
  std::vector<std::string> op_delve(const std::vector<std::string> &tokens);
  std::vector<std::string> op_undo(const std::vector<std::string> &tokens);
  std::vector<std::string> op_eval(const std::vector<std::string> &tokens);
  std::vector<std::string> op_query(const std::vector<std::string> &tokens);
  std::vector<std::string> op_stats(const std::vector<std::string> &tokens);
  std::string verdict(i64 balance) const;

 private:
  Registry registry_;
  Journal journal_;
};

std::vector<std::string> ops_dispatch(Engine &engine, const std::string &command,
                                      const std::vector<std::string> &tokens);

}  // namespace engine
