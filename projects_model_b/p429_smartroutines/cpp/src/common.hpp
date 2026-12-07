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

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

struct Exercise {
    std::string id;
    std::string name;
    std::string muscle;
    int minutes = 0;
    int intensity = 0;
    std::string equip;
};

struct Profile {
    std::string uid;
    int level = 0;
    std::string goal;
    int minutes = 0;
    std::string equip;
};

struct Routine {
    std::string rid;
    std::string uid;
    std::vector<std::string> entries;
    int minutes = 0;
    int load = 0;
    std::string focus;
};

struct LogEntry {
    std::string uid;
    std::string rid;
    int minutes = 0;
    int effort = 0;
    int score = 0;
};

struct UpdatePatch {
    std::string id;
    int minutes = 0;
    int intensity = 0;
    std::string equip;
};

struct LogArgs {
    std::string uid;
    std::string rid;
    int minutes = 0;
    int effort = 0;
};

struct Snapshot {
    std::unordered_map<std::string, Exercise> exercises;
    std::unordered_map<std::string, Profile> profiles;
    std::unordered_map<std::string, Routine> routines;
    std::vector<LogEntry> logs;
};

struct LeaderRow {
    std::string uid;
    i64 score = 0;
    i64 minutes = 0;
    int logs = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_parse_int(const std::string &text, i64 &out);
std::string lex_parse_id(const std::string &text);
std::string lex_parse_enum(const std::string &text,
                           const std::vector<std::string> &allowed);
std::string lex_parse_name(const std::string &text);
bool lex_in_range(i64 value, i64 low, i64 high);

Exercise dom_build_exercise(const std::vector<std::string> &args);
UpdatePatch dom_build_update(const std::vector<std::string> &args);
Profile dom_build_profile(const std::vector<std::string> &args);
LogArgs dom_build_log_args(const std::vector<std::string> &args);
int dom_target_intensity(const Profile &profile);
Routine dom_build_routine(const std::string &rid, const Profile &profile,
                          const std::vector<Exercise> &library);

class Registry {
public:
    std::unordered_map<std::string, Exercise> exercises;
    std::unordered_map<std::string, Profile> profiles;
    std::unordered_map<std::string, Routine> routines;
    std::vector<LogEntry> logs;

    std::size_t exercise_count() const { return exercises.size(); }
    int log_count() const { return static_cast<int>(logs.size()); }
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    int add_exercise(const Exercise &exercise);
    Exercise update_exercise(const UpdatePatch &patch);
    void put_profile(const Profile &profile);
    const Profile &get_profile(const std::string &uid) const;
    void add_routine(const Routine &routine);
    const Routine &get_routine(const std::string &rid) const;
    void add_log(const LogEntry &entry);
    std::vector<LogEntry> user_logs(const std::string &uid) const;
    std::vector<Routine> user_routines(const std::string &uid) const;
    std::vector<Exercise> exercises_for(const std::string &muscle, i64 maxmin) const;
    std::map<std::string, LeaderRow> totals_by_user() const;
};

class Journal {
public:
    explicit Journal(Registry &registry) : registry_(registry) {}
    void record();
    int depth() const { return static_cast<int>(history_.size()); }
    bool can_undo(i64 steps) const;
    int undo(i64 steps);

private:
    Registry &registry_;
    std::deque<Snapshot> history_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal)
        : registry_(registry), journal_(journal) {}
    std::vector<std::string> apply_add(const std::vector<std::string> &args);
    std::vector<std::string> apply_update(const std::vector<std::string> &args);
    std::vector<std::string> apply_profile(const std::vector<std::string> &args);
    std::vector<std::string> apply_gen(const std::vector<std::string> &args);
    std::vector<std::string> apply_filter(const std::vector<std::string> &args);
    std::vector<std::string> apply_log(const std::vector<std::string> &args);
    std::vector<std::string> apply_report(const std::vector<std::string> &args);
    std::vector<std::string> apply_leaderboard(const std::vector<std::string> &args);
    std::vector<std::string> apply_rollback(const std::vector<std::string> &args);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Exercise> srch_filter(const Registry &registry, const std::string &muscle,
                                  i64 maxmin);
std::vector<LeaderRow> srch_leaderboard(const Registry &registry, i64 k);
std::string srch_focus(const Registry &registry, const std::string &uid);

i64 met_average(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
std::string met_report(const Registry &registry, const std::string &uid);
std::vector<std::string> met_render_filter(const std::vector<Exercise> &rows);
std::vector<std::string> met_render_leaderboard(const std::vector<LeaderRow> &rows);
i64 met_score(int minutes, int effort, int planned);

}  // namespace engine
