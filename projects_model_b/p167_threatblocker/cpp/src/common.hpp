#ifndef THREATBLOCKER_COMMON_HPP
#define THREATBLOCKER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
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
  UnknownField,
  MissingField,
  Duplicate,
  NotFound,
  Conflict,
  Policy,
  NoHistory,
  UnknownCommand
};

struct Field {
  std::string key;
  std::string value;
};

struct Reply {
  bool ok = true;
  std::vector<std::string> lines;
};

struct Entity {
  std::string ident;
  std::string channel;
  std::string status;
  i64 severity = 0;
  i64 confidence = 0;
  i64 nbytes = 0;
  i64 score() const;
};

struct EntityRow {
  std::string ident;
  std::string channel;
  std::string status;
  i64 severity = 0;
  i64 confidence = 0;
  i64 nbytes = 0;
};

struct Criteria {
  bool has_channel = false;
  bool has_status = false;
  std::string channel;
  std::string status;
  i64 min_score = 0;
  i64 max_score = 100;
};

inline const std::vector<std::string> kChannels = {"NET", "PROC", "FILE"};
inline const std::vector<std::string> kStatuses = {"ACTIVE", "BLOCKED", "QUARANTINED", "CLEARED"};
inline const std::vector<std::string> kModes = {"BLOCK", "QUARANTINE", "CLEAR"};
inline const std::vector<std::string> kSorts = {"SCORE", "ID", "BYTES"};
constexpr i64 kAutoBlockScore = 85;
constexpr i64 kBlockFloor = 40;
constexpr i64 kQuarantineFloor = 20;
constexpr i64 kSeverityMax = 100;
constexpr i64 kConfidenceMax = 10000;
constexpr i64 kBytesMax = 1000000000;
constexpr i64 kOutlierDelta = 25;
constexpr std::size_t kHistoryLimit = 64;

std::string lex_upper(const std::string& text);
std::string lex_lower(const std::string& text);
Status lex_split(const std::string& line, std::string& command, std::vector<Field>& fields);
Status lex_int(const std::string& text, i64 low, i64 high, i64& out);
Status lex_enum(const std::string& text, const std::vector<std::string>& allowed, std::string& out);
Status lex_id(const std::string& text, std::string& out);
std::string lex_error(Status status);

Status dom_make(const std::string& ident, const std::string& channel, i64 severity,
                i64 confidence, i64 nbytes, Entity& out);
std::string dom_target(const std::string& mode);
i64 dom_floor(const std::string& status);
void dom_auto(i64 score, std::string& status, int& auto_flag);

class Registry {
 public:
  Registry();
  bool has(const std::string& ident) const;
  Entity* get(const std::string& ident);
  void add(const Entity& entity);
  std::size_t size() const;
  std::vector<Entity*> entities();
  std::vector<EntityRow> snapshot() const;
  void restore(const std::vector<EntityRow>& rows);
  void note_update();
  void note_auto_block();
  i64 registered_count() const;
  i64 update_count() const;
  i64 auto_block_count() const;

 private:
  std::unordered_map<std::string, Entity> rows_;
  std::vector<std::string> order_;
  i64 registered_ = 0;
  i64 updates_ = 0;
  i64 auto_blocks_ = 0;
};

class JournalLog {
 public:
  explicit JournalLog(std::size_t limit = kHistoryLimit);
  void record(const std::vector<EntityRow>& rows);
  std::size_t available() const;
  bool rollback(i64 steps, std::vector<EntityRow>& out);
  void clear();

 private:
  std::deque<std::vector<EntityRow>> entries_;
  std::size_t limit_;
};

class OperationEngine {
 public:
  OperationEngine();
  Reply handle(const std::string& command, const std::vector<Field>& fields);
  Reply create(const std::vector<Field>& fields);
  Reply update(const std::vector<Field>& fields);
  Reply contain(const std::vector<Field>& fields);
  Reply inspect(const std::vector<Field>& fields);
  Reply rollback(const std::vector<Field>& fields);
  Reply filter_rows(const std::vector<Field>& fields);
  Reply report(const std::vector<Field>& fields);

 private:
  Registry registry_;
  JournalLog journal_;
};

std::vector<Entity*> srch_select(std::vector<Entity*> rows, const Criteria& crit,
                                 const std::string& mode, i64 limit);
std::string met_report(const std::vector<Entity*>& rows, const std::string& scope);

}  // namespace engine

#endif  // THREATBLOCKER_COMMON_HPP
