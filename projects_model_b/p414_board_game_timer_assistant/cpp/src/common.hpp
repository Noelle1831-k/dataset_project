#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
  Ok = 0,
  Syntax,
  BadArg,
  NotFound,
  Empty,
  Duplicate,
  InvalidState,
  OutOfRange
};

inline const std::string kActive = "ACTIVE";
inline const std::string kPaused = "PAUSED";
inline const std::string kFinished = "FINISHED";

struct CliError {
  Status code;
  std::string detail;
};

[[noreturn]] inline void fail(Status code, const std::string &detail) {
  throw CliError{code, detail};
}

inline std::string status_name(Status code) {
  switch (code) {
    case Status::Ok: return "OK";
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Duplicate: return "DUP";
    case Status::InvalidState: return "STATE";
    case Status::OutOfRange: return "RANGE";
  }
  return "ARG";
}

struct Timer {
  std::string ident;
  std::string phase;
  i64 turns = 0;
  i64 budget = 0;
  i64 alert = 0;
  i64 used = 0;
  i64 elapsed = 0;
  i64 alerts = 0;
  bool flagged = false;
  std::string status = kActive;
  i64 total_turns = 0;
};

struct TokenPair {
  std::string key;
  std::string value;
};

struct ParseLine {
  std::string cmd;
  std::vector<TokenPair> pairs;
};

struct Registry {
  std::map<std::string, Timer> index;
};

struct JournalEntry {
  std::string op;
  std::string ident;
  bool present = false;
  Timer before;
};

struct Journal {
  std::deque<JournalEntry> entries;
};

struct Engine {
  Registry registry;
  Journal journal;
  i64 commands = 0;
  i64 ticks = 0;
  i64 rollbacks = 0;
};

std::string lex_trim(const std::string &raw);
bool lex_has(const ParseLine &line, const std::string &key);
std::string lex_value(const ParseLine &line, const std::string &key);
ParseLine lex_parse(const std::string &line);
void lex_check(const ParseLine &line, const std::vector<std::string> &allowed,
               const std::vector<std::string> &required);
i64 lex_int(const ParseLine &line, const std::string &key, i64 low, i64 high);
std::string lex_name(const ParseLine &line, const std::string &key,
                     std::size_t limit);

Timer dom_create(const std::string &ident, const std::string &phase, i64 turns,
                 i64 budget, i64 alert);
i64 dom_remaining(const Timer &timer);
bool dom_hold(Timer &timer);
bool dom_resume(Timer &timer);
bool dom_end_turn(Timer &timer);
bool dom_consume(Timer &timer, i64 seconds, i64 &ended, bool &alerted);

bool reg_add(Registry &registry, const Timer &timer);
Timer *reg_get(Registry &registry, const std::string &ident);
void reg_restore(Registry &registry, const std::string &ident, bool present,
                 const Timer &before);
std::size_t reg_size(const Registry &registry);
std::vector<Timer> reg_all(const Registry &registry);

void jrn_record(Journal &journal, const std::string &op,
                const std::string &ident, bool present, const Timer &before);
std::size_t jrn_size(const Journal &journal);
bool jrn_take(Journal &journal, i64 count,
              std::vector<JournalEntry> &batch);

std::vector<std::string> ops_register(Engine &engine, const std::string &ident,
                                      const std::string &phase, i64 turns,
                                      i64 budget, i64 alert);
std::vector<std::string> ops_tick(Engine &engine, const std::string &ident,
                                  i64 seconds);
std::vector<std::string> ops_hold(Engine &engine, const std::string &ident);
std::vector<std::string> ops_resume(Engine &engine, const std::string &ident);
std::vector<std::string> ops_next(Engine &engine, const std::string &ident);
std::vector<std::string> ops_rollback(Engine &engine, i64 count);
std::vector<std::string> ops_filter(const Engine &engine,
                                    const std::string &phase,
                                    const std::string &state,
                                    const std::string &alert);
std::vector<std::string> ops_rank(const Engine &engine, i64 limit,
                                  const std::string &phase);
std::vector<std::string> ops_report(Engine &engine, const std::string &ident);
std::vector<std::string> ops_stats(const Engine &engine);

bool srch_match(const Timer &timer, const std::string &phase,
                const std::string &state, const std::string &alert);
std::vector<Timer> srch_select(std::vector<Timer> items,
                               const std::string &phase,
                               const std::string &state,
                               const std::string &alert);
std::vector<Timer> srch_topk(std::vector<Timer> items, i64 limit,
                             const std::string &phase);

i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, i64 num, i64 den);
std::vector<std::string> met_filter(const std::vector<Timer> &rows);
std::vector<std::string> met_rank(const std::vector<Timer> &rows);
std::vector<std::string> met_stats(const std::vector<Timer> &items, i64 ticks,
                                   i64 rollbacks);

}  // namespace engine

#endif
