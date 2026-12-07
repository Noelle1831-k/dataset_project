#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    Status status;
    std::string code;
    EngineError(Status st, std::string cd) : status(st), code(std::move(cd)) {}
};

constexpr i64 MIN_PLAN = 5;
constexpr i64 MAX_PLAN = 600;
constexpr i64 MAX_ID = 999999;
constexpr i64 SCORE_MAX = 10000;

struct Session {
    i64 sid = 0;
    std::string lang;
    std::string skill;
    i64 minutes = 0;
    i64 difficulty = 0;
    std::string status = "planned";
    i64 actual = 0;
    i64 score = 0;
    i64 logs = 0;
};

struct FilterQuery {
    std::string skill;
    i64 min_minutes = 0;
    i64 min_score = 0;
};

struct MetricBundle {
    i64 count = 0;
    i64 planned = 0;
    i64 actual = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 best = 0;
    i64 completed = 0;
};

std::vector<std::string> split_tokens(const std::string &line);
void require_arity(const std::vector<std::string> &tokens, std::size_t expected);
i64 decode_int(const std::string &token, i64 low, i64 high, const std::string &code = "RANGE");
std::string decode_ident(const std::string &token);
std::string decode_skill(const std::string &token, const std::vector<std::string> &allowed);
std::string decode_command(const std::string &token);

const std::vector<std::string> &skill_catalog();
Session build_session(i64 sid, const std::string &lang, const std::string &skill,
                      i64 minutes, i64 difficulty);
void apply_log(Session &session, i64 minutes, i64 score);
i64 pace_bps(const Session &session);
bool is_overrun(const Session &session);
std::string session_row(const Session &session);

class Registry {
public:
    void add(const Session &session);
    void restore(const Session &session);
    void replace(const Session &session);
    const Session *find(i64 sid) const;
    const Session &require_session(i64 sid) const;
    Session &require_mutable(i64 sid);
    void remove_session(i64 sid);
    std::vector<Session> all() const;
    std::vector<Session> by_lang(const std::string &lang) const;
    std::size_t count() const;

private:
    std::map<i64, Session> items_;
};

struct JournalEntry {
    std::string kind;
    i64 sid = 0;
    bool has_snapshot = false;
    Session snapshot;
};

class Journal {
public:
    void record_register(i64 sid);
    void record_log(const Session &snapshot);
    void record_remove(const Session &snapshot);
    std::size_t size() const;
    i64 undo(Registry &registry, i64 steps);

private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    std::vector<std::string> register_session(const std::vector<std::string> &tokens);
    std::vector<std::string> log_practice(const std::vector<std::string> &tokens);
    std::vector<std::string> remove_session(const std::vector<std::string> &tokens);

    Registry registry;
    Journal journal;
};

FilterQuery decode_filter(const std::vector<std::string> &tokens);
std::vector<std::string> apply_filter(const Registry &registry, const FilterQuery &query);
std::vector<std::string> build_leaderboard(const Registry &registry, i64 k);

i64 median_value(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
MetricBundle evaluate_metrics(const std::vector<Session> &items);
std::vector<std::string> render_report(const Registry &registry, const std::string &lang);

int run(std::istream &input);

}  // namespace engine
