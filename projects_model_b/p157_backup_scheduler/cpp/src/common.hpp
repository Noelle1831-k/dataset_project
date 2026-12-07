#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct ProtocolError {
  std::string code;
  explicit ProtocolError(const std::string &value) : code(value) {}
};

struct Job {
  std::string id;
  std::string src;
  std::string dest;
  std::string freq;
  i64 size = 0;
  i64 priority = 0;
  std::string status = "READY";
  i64 runs = 0;
  i64 failures = 0;
  i64 bytes = 0;
  std::string last = "none";
};

using Pairs = std::map<std::string, std::string>;

struct Bounds {
  bool has_freq = false;
  bool has_dest = false;
  bool has_status = false;
  bool has_min = false;
  bool has_max = false;
  std::string freq;
  std::string dest;
  std::string status;
  i64 min_size = 0;
  i64 max_size = 0;
};

struct Registry {
  std::map<std::string, Job> index;
  std::deque<std::string> order;
  i64 registers = 0;
  i64 removals = 0;

  bool has(const std::string &id) const;
  Job *find(const std::string &id);
  Status resolve(const std::string &id, Job &out) const;
  void add(const Job &job);
  bool remove(const std::string &id);
  i64 size() const;
  std::vector<Job> all() const;
  std::map<std::string, i64> count_status() const;
  std::vector<Job> snapshot() const;
  void restore(const std::vector<Job> &rows);
};

struct JournalEntry {
  std::string op;
  std::vector<Job> rows;
};

struct JournalLog {
  std::vector<JournalEntry> entries;

  void record(const std::string &op, const std::vector<Job> &rows);
  i64 depth() const;
  std::vector<Job> replay(i64 steps);
  std::string last_op() const;
  std::map<std::string, i64> tally() const;
};

struct OperationEngine {
  Registry *registry;
  JournalLog *journal;

  OperationEngine(Registry *reg, JournalLog *log);
  Job *require(const std::string &id);
  std::vector<std::string> register_job(const Pairs &pairs);
  std::vector<std::string> update_job(const Pairs &pairs);
  std::vector<std::string> remove_job(const Pairs &pairs);
  std::vector<std::string> run_job(const Pairs &pairs);
  std::vector<std::string> rollback_job(const Pairs &pairs);
};

struct Stats {
  i64 n = 0;
  i64 total = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p95 = 0;
  i64 outliers = 0;
};

std::vector<std::string> tokenize(const std::string &line);
Pairs split_pairs(const std::vector<std::string> &tokens);
void require_keys(const Pairs &pairs, const std::vector<std::string> &keys);
void reject_unknown(const Pairs &pairs, const std::vector<std::string> &allowed);
i64 parse_int(const std::string &text, i64 lo, i64 hi, const std::string &code);
std::string parse_id(const std::string &text);

void check_freq(const std::string &freq);
i64 check_size(i64 value);
i64 check_priority(i64 value);
bool valid_status(const std::string &status);
i64 freq_weight(const std::string &freq);
i64 job_score(const Job &job);
Job make_job(const std::string &id, const std::string &src, const std::string &dest,
             const std::string &freq, i64 size, i64 priority);
void settle_success(Job &job);
void bump_failure(Job &job);

bool match_job(const Job &job, const Bounds &bounds);
std::vector<Job> filter_jobs(const Registry &registry, const Bounds &bounds);
bool rank_before(const Job &left, const Job &right);
std::vector<Job> leaderboard(const Registry &registry, i64 top);
std::vector<Job> sort_by_size(const Registry &registry);

Stats evaluate_metrics(const std::vector<Job> &jobs);
std::string render_job(const Job &job);
std::string render_rank(i64 position, const Job &job);
std::string render_inspect(const Job &job);
std::vector<std::string> render_report(const Registry &registry, const JournalLog &journal);

}  // namespace engine

#endif
