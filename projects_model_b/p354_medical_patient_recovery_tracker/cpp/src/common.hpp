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
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, Range, Syntax, Duplicate, NotFound, Locked, Empty, Unknown };

const char *status_code(Status status);

struct EngineError {
    Status status;

    explicit EngineError(Status value) : status(value) {}
};

struct LexPair {
    std::string key;
    std::string value;
};

struct Lexed {
    std::string command;
    std::vector<LexPair> pairs;

    bool has(const std::string &key) const;
    const std::string *find(const std::string &key) const;
};

extern const char *const kStatusActive;
extern const char *const kStatusHold;
extern const char *const kStatusDischarged;
extern const char *const kKindMed;
extern const char *const kKindPt;
extern const char *const kKindAppt;

const std::vector<std::string> &dom_plans();
const std::vector<std::string> &dom_kinds();
const std::vector<std::string> &dom_statuses();

struct Milestone {
    int seq;
    std::string kind;
    i64 points;

    Milestone(int index, const std::string &label, i64 value);
    Milestone clone() const;
};

struct Patient {
    std::string pid;
    std::string name;
    std::string plan;
    i64 baseline = 0;
    std::string status;
    std::vector<Milestone> milestones;

    Patient() = default;
    Patient(const std::string &id, const std::string &label, const std::string &tier, i64 base);

    i64 weighted_total() const;
    i64 score() const;
    i64 adherence_bps() const;
    std::string last_kind() const;
    std::string trend() const;
    Patient clone() const;
};

Patient dom_build_patient(const std::string &pid, const std::string &name,
                          const std::string &plan, i64 baseline);
Milestone dom_add_milestone(Patient &patient, const std::string &kind, i64 points);
void dom_change_status(Patient &patient, const std::string &status);
bool dom_valid_name(const std::string &text);
i64 dom_weight(const std::string &kind);

struct Registry {
    std::unordered_map<std::string, Patient> store;
    std::vector<std::string> order;
    std::map<std::string, i64> counts;

    Registry();

    i64 size() const;
    bool exists(const std::string &pid) const;
    Patient *get(const std::string &pid);
    Patient &require_patient(const std::string &pid);
    Patient &insert(const Patient &patient);
    Patient &restore(const Patient &snapshot);
    void retally();
    void mark_status(const std::string &old_status, const std::string &new_status);
    std::vector<Patient *> scan();
    bool remove(const std::string &pid);
    i64 index_of(const std::string &pid) const;
    i64 count_for(const std::string &status);
};

struct Event {
    i64 seq;
    std::string pid;
    std::string kind;
    bool has_prev;
    Patient prev;
    i64 slot;

    Event(i64 index, const std::string &owner, const std::string &label,
          const Patient *snapshot, i64 position);
};

struct JournalLog {
    std::vector<Event> events;
    std::vector<Event> archived;
    i64 next_seq = 1;

    void record(const std::string &pid, const std::string &kind, const Patient *prev, i64 slot);
    i64 size() const;
    i64 archived_count() const;
    bool is_empty() const;
    std::vector<const Event *> last_for(const std::string &pid, i64 steps) const;
    std::vector<const Event *> last_global(i64 steps) const;
    i64 drop(const std::vector<const Event *> &batch);
};

struct OperationEngine {
    Registry &registry;
    JournalLog &journal;

    OperationEngine(Registry &reg, JournalLog &log) : registry(reg), journal(log) {}

    std::string register_patient(const std::string &pid, const std::string &name,
                                 const std::string &plan, i64 baseline);
    std::string add_milestone(const std::string &pid, const std::string &kind, i64 points);
    std::string update_status(const std::string &pid, const std::string &status);
    std::string report(const std::string &pid);
    std::string rollback(const std::string *pid, i64 steps);

private:
    void replay(const std::vector<const Event *> &events);
};

bool srch_matches(const Patient &patient, const std::string *status, const std::string *plan,
                  const std::string *kind, bool has_min, i64 min_score);
std::vector<Patient *> srch_filter(Registry &registry, const std::string *status,
                                   const std::string *plan, const std::string *kind,
                                   bool has_min, i64 min_score, const std::string &sort_key,
                                   i64 limit);
std::vector<std::pair<i64, Patient *>> srch_leaderboard(Registry &registry, i64 top_k);
bool srch_sort_valid(const std::string &sort_key);

i64 met_mean(const std::vector<i64> &values);
i64 met_median(std::vector<i64> values);
std::string met_band(i64 score);
std::string met_report(const Patient &patient);
std::string met_row(const Patient &patient);
std::vector<std::string> met_filter_block(const std::vector<Patient *> &patients);
std::vector<std::string> met_leaderboard_block(const std::vector<std::pair<i64, Patient *>> &ranked);

Lexed lex_line(const std::string &line);
i64 lex_int(const Lexed &lexed, const std::string &key, i64 lo, i64 hi, bool required, i64 fallback);
std::string lex_word(const Lexed &lexed, const std::string &key,
                     const std::vector<std::string> &allowed, bool required,
                     const std::string &fallback);
std::string lex_require(const Lexed &lexed, const std::string &key);
void lex_reject_extra(const Lexed &lexed, const std::vector<std::string> &allowed);
bool lex_is_int(const std::string &text);

}  // namespace engine
