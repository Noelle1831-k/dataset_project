#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
namespace engine {
using i64 = long long;
constexpr i64 MIN_SEVERITY = 0;
constexpr i64 MAX_SEVERITY = 100;
constexpr i64 DAY_MIN = 1;
constexpr i64 DAY_MAX = 366;
constexpr i64 LEADERBOARD_MAX = 10;
enum class Status { Ok, BadArg, NotFound, Empty };
struct Record { std::string rid; std::string symptom; i64 severity = 0; i64 day = 0; i64 revisions = 1; };
struct Registry {
  std::unordered_map<std::string, Record> rows;
  i64 count() const; bool has(const std::string& rid) const;
  const Record* get(const std::string& rid) const;
  bool add(const Record& record); bool remove(const std::string& rid);
  void replace(const Record& record); std::vector<Record> all() const;
  std::vector<Record> by_symptom(const std::string& symptom) const;
};
struct JournalEntry { std::string kind; std::string rid; Record before; bool has_before = false; };
struct Journal {
  std::vector<JournalEntry> entries;
  void record(const std::string& kind, const std::string& rid, const Record* before);
  i64 undo(Registry& registry, i64 steps);
};
struct Operations {
  Registry& registry; Journal& journal;
  Operations(Registry& r, Journal& j) : registry(r), journal(j) {}
  std::vector<std::string> log(const std::vector<std::string>& args);
  std::vector<std::string> update(const std::vector<std::string>& args);
  std::vector<std::string> remove(const std::vector<std::string>& args);
  std::vector<std::string> inspect(const std::vector<std::string>& args);
  std::vector<std::string> rollback(const std::vector<std::string>& args);
};
std::vector<std::string> tokenize(const std::string& line);
bool parse_command(const std::string& text, std::string& out);
bool parse_id(const std::string& text, std::string& out);
bool parse_word(const std::string& text, std::string& out);
bool parse_int(const std::string& text, i64 low, i64 high, i64& out);
Record clone_record(const Record& record);
bool valid_record(const Record& record);
bool adjust_severity(Record& record, i64 severity);
std::vector<std::string> filter_records(const std::vector<Record>& records, const std::string& symptom, i64 low, i64 high);
std::vector<std::string> leaderboard(const std::vector<Record>& records, i64 top_k);
struct Summary { i64 count = 0; i64 mean_bp = 0; i64 median = 0; i64 maxv = 0; i64 minv = 0; i64 spread = 0; };
bool compute_summary(const std::vector<Record>& records, Summary& out);
std::string format_report(const std::string& symptom, const std::vector<Record>& records);
}  // namespace engine
