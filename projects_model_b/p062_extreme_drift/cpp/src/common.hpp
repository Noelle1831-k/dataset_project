#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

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

enum class Status {
  Ok = 0,
  Syntax,
  BadArg,
  Range,
  Dup,
  NotFound,
  NoSession,
  Limit,
  Empty,
  Overflow,
};

struct LexError {
  Status code;
  explicit LexError(Status value) : code(value) {}
};

struct DriftDriver {
  std::string id;
  std::string car_class;
  i64 grip = 0;
  i64 power = 0;
  i64 runs = 0;
  i64 total = 0;
  i64 best = 0;
  i64 spins = 0;
  std::string grade = "NONE";
};

struct Session {
  std::string track;
  i64 surface_grip = 0;
  bool active = false;
};

struct Snapshot {
  std::vector<DriftDriver> drivers;
  Session session;
};

struct JournalEntry {
  std::string kind;
  Snapshot pre_state;
};

struct TrackProfile {
  i64 lo_speed;
  i64 hi_speed;
  i64 lo_angle;
  i64 hi_angle;
  i64 multiplier;
};

struct RunResult {
  i64 score;
  std::string grade;
  bool spin;
};

struct Outcome {
  std::vector<std::string> lines;
  bool stop;
};

std::vector<std::string> tokenize(const std::string &line);
int arity_for(const std::string &head);
void check_arity(const std::vector<std::string> &tokens);
i64 parse_integer(const std::string &token, i64 lo, i64 hi);
i64 parse_unsigned(const std::string &token, i64 lo, i64 hi);
bool valid_id(const std::string &token);
std::string require_id(const std::string &token);
const char *status_code(Status status);

extern const std::map<std::string, TrackProfile> kTracks;
extern const std::map<std::string, i64> kCarBps;
bool is_class(const std::string &name);
bool is_track(const std::string &name);
TrackProfile track_profile(const std::string &code);
i64 clamp_value(i64 value, i64 lo, i64 hi);
DriftDriver create_driver(const std::string &id, const std::string &car_class, i64 grip, i64 power);
std::string tier_for(i64 total);
i64 control_value(const DriftDriver &driver, const TrackProfile &profile, i64 angle, i64 taps);
RunResult score_run(const DriftDriver &driver, const Session &session, i64 sector,
                    i64 speed, i64 angle, i64 taps);

class Registry {
 public:
  Registry();
  size_t count() const;
  bool has(const std::string &id) const;
  DriftDriver &get(const std::string &id);
  void add(const DriftDriver &driver);
  std::vector<DriftDriver> all_drivers() const;
  i64 total_runs() const;
  Snapshot snapshot() const;
  void restore(const Snapshot &snap);
  bool has_session() const;
  const Session &session() const;
  void set_session(const Session &next);

 private:
  std::unordered_map<std::string, DriftDriver> drivers_;
  std::vector<std::string> order_;
  Session session_;
};

class JournalLog {
 public:
  explicit JournalLog(size_t capacity = 256);
  void record(const std::string &kind, const Snapshot &pre);
  size_t depth() const;
  std::string last_kind() const;
  std::pair<size_t, Snapshot> rollback(i64 steps);

 private:
  std::deque<JournalEntry> entries_;
  size_t capacity_;
};

class OperationEngine {
 public:
  OperationEngine(Registry &registry, JournalLog &journal);
  std::vector<std::string> op_init(const std::vector<std::string> &tokens);
  std::vector<std::string> op_register(const std::vector<std::string> &tokens);
  std::vector<std::string> op_run(const std::vector<std::string> &tokens);
  std::vector<std::string> op_tune(const std::vector<std::string> &tokens);
  std::vector<std::string> op_inspect(const std::vector<std::string> &tokens);
  std::vector<std::string> op_rollback(const std::vector<std::string> &tokens);
  Registry &registry();

 private:
  Registry &registry_;
  JournalLog &journal_;
};

std::vector<std::string> filter_drivers(const std::vector<DriftDriver> &drivers, i64 min_total,
                                       const std::string &car_class);
std::vector<std::string> leaderboard(const std::vector<DriftDriver> &drivers, i64 top_k);
i64 count_below(const std::vector<DriftDriver> &drivers, i64 threshold);
bool is_filter_class(const std::string &value);

i64 percentile90(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &values);
i64 evaluate_mean(const std::vector<DriftDriver> &drivers);
std::string render_stats(const std::vector<DriftDriver> &drivers);

constexpr i64 kInt64Max = 9223372036854775807LL;
constexpr i64 kMaxDrivers = 64;
constexpr size_t kMaxHistory = 256;

}  // namespace engine

#endif
