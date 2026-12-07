#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

constexpr i64 kMaxBps = 10000;
constexpr i64 kMaxDist = 1000000000;
constexpr i64 kMaxMins = 1000000000;
constexpr i64 kMaxBudget = 1000000000000;

const char *const kActive = "ACTIVE";
const char *const kPaused = "PAUSED";
const char *const kClosed = "CLOSED";

struct Trip {
  i64 id;
  std::string name;
  std::string route;
  i64 dist;
  i64 mins;
  i64 budget;
  i64 score;
  std::string status;

  Trip();
};

struct Request {
  std::string verb;
  std::vector<std::pair<std::string, std::string> > fields;
  bool blank;

  Request();

  bool has(const std::string &key) const;
  std::string value(const std::string &key) const;
};

// lexer.cpp ---------------------------------------------------------------
StatusCode lex_split(const std::string &line, Request &req, std::string &err);
StatusCode lex_req_int(const Request &req, const std::string &key, i64 &out, std::string &err);
StatusCode lex_opt_int(const Request &req, const std::string &key, i64 fallback, i64 &out,
                       std::string &err);
StatusCode lex_req_word(const Request &req, const std::string &key, std::string &out,
                        std::string &err);
StatusCode lex_opt_word(const Request &req, const std::string &key, std::string &out,
                        std::string &err);
StatusCode lex_req_enum(const Request &req, const std::string &key,
                        const std::vector<std::string> &allowed, std::string &out,
                        std::string &err);
StatusCode lex_opt_enum(const Request &req, const std::string &key,
                        const std::vector<std::string> &allowed, const std::string &fallback,
                        std::string &out, std::string &err);
bool lex_valid_word(const std::string &text);
bool lex_digits(const std::string &text);

// domain.cpp --------------------------------------------------------------
i64 dom_speed_bps(i64 dist, i64 mins);
i64 dom_value_bps(i64 dist, i64 budget);
i64 dom_score(i64 dist, i64 mins, i64 budget);
StatusCode dom_check(i64 dist, i64 mins, i64 budget, std::string &err);
StatusCode dom_build(i64 id, const std::string &name, const std::string &route, i64 dist,
                     i64 mins, i64 budget, const std::string &status, Trip &out,
                     std::string &err);
StatusCode dom_transition(const std::string &current, const std::string &target,
                          std::string &out, std::string &err);
bool dom_open(const Trip &trip);
const std::vector<std::string> &dom_statuses();

// registry.cpp ------------------------------------------------------------
struct Registry {
  std::unordered_map<i64, Trip> items;
  i64 dist_total;
  i64 mins_total;
  i64 budget_total;

  Registry();

  std::size_t size() const;
  bool has(i64 id) const;
  const Trip *get(i64 id) const;
  void add(const Trip &trip);
  void replace(const Trip &trip);
  bool drop(i64 id, Trip &evicted);
  std::vector<Trip> ordered(bool descending) const;
  i64 closed_budget() const;
  void uncount(const Trip &trip);
};

// journal.cpp -------------------------------------------------------------
struct JournalEntry {
  std::string kind;
  i64 id;
  bool has_before;
  bool has_after;
  Trip before;
  Trip after;

  JournalEntry();
};

struct JournalLog {
  std::vector<JournalEntry> entries;

  JournalLog();

  std::size_t depth() const;
  void record_add(const Trip &trip);
  void record_patch(const Trip &before, const Trip &after);
  void record_del(const Trip &trip);
  bool pop(JournalEntry &out);
  void clear();
};

// ops.cpp -----------------------------------------------------------------
struct TripPatch {
  bool has_dist;
  bool has_mins;
  bool has_budget;
  bool has_route;
  bool has_status;
  i64 dist;
  i64 mins;
  i64 budget;
  std::string route;
  std::string status;

  TripPatch();

  bool empty() const;
};

struct OperationEngine {
  Registry *registry;
  JournalLog *journal;

  OperationEngine(Registry &reg, JournalLog &log);

  StatusCode register_trip(i64 id, const std::string &name, const std::string &route,
                           i64 dist, i64 mins, i64 budget, Trip &out, std::string &err);
  StatusCode update_trip(i64 id, const TripPatch &patch, Trip &out, std::string &err);
  StatusCode remove_trip(i64 id, Trip &out, std::string &err);
  std::size_t rollback(i64 steps);
  StatusCode touch_score(i64 id, Trip &out, std::string &err);

 private:
  void invert(const JournalEntry &entry);
};

// search.cpp --------------------------------------------------------------
bool srch_rank_less(const Trip &left, const Trip &right);
std::vector<Trip> srch_filter(const Registry &reg, bool has_route, const std::string &route,
                              bool has_min, i64 low, bool has_max, i64 high, bool has_status,
                              const std::string &status, bool descending);
std::vector<Trip> srch_topk(const Registry &reg, i64 k, bool has_route, const std::string &route,
                            bool has_status, const std::string &status);
bool srch_pick_low(const Trip &candidate, const Trip &held);

// metrics.cpp -------------------------------------------------------------
struct ReportStats {
  i64 count;
  i64 dist_total;
  i64 mins_total;
  i64 budget_total;
  i64 burned;
  i64 score_mean;
  i64 score_median;
  i64 score_p90;
  i64 score_min;
  i64 score_max;

  ReportStats();
};

i64 met_mean(const std::vector<i64> &scores);
i64 met_median(const std::vector<i64> &scores);
i64 met_percentile(const std::vector<i64> &scores, i64 pct);
ReportStats met_compute(const Registry &reg);
std::string met_render_report(const ReportStats &stats);
std::string met_render_trip(const Trip &trip);
std::string met_render_rank(i64 rank, const Trip &trip);
std::string met_render_inspect(const Trip &trip, std::size_t depth);
std::vector<i64> met_outliers(const Registry &reg, i64 low, i64 high);

// main.cpp ---------------------------------------------------------------
struct Router {
  Registry registry;
  JournalLog journal;
  OperationEngine engine;

  Router();

  std::vector<std::string> handle(const Request &req, bool &stop);
};

int run_stream(std::istream &in, std::ostream &out);

}  // namespace engine
