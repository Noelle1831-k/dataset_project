#pragma once
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, State };

struct Exercise {
    std::string ex_id;
    std::string name;
    std::string condition;
    i64 level = 0;
    i64 reps = 0;
    i64 hold = 0;
    i64 impact = 0;
};

struct Enrollment {
    std::string patient;
    std::string ex_id;
    i64 days = 0;
    i64 goal = 0;
};

struct Session {
    std::string patient;
    std::string ex_id;
    i64 reps = 0;
    i64 pain = 0;
    i64 adherence = 0;
};

struct ParsedLine {
    bool has_command = false;
    std::string command;
    Args args;
    std::string error;
};

struct IntArg {
    bool ok = true;
    bool present = false;
    i64 value = 0;
    std::string error;
};

struct TextArg {
    bool ok = true;
    bool present = false;
    std::string value;
    std::string error;
};

struct RegistryState {
    std::unordered_map<std::string, Exercise> exercises;
    std::unordered_map<std::string, Enrollment> plans;
    std::unordered_map<std::string, std::vector<Session>> sessions;
    i64 total_sessions = 0;
};

struct Stats {
    bool found = false;
    bool empty = false;
    i64 sessions = 0;
    i64 completion_bp = 0;
    i64 completion = 0;
    i64 adherence = 0;
    i64 pain_tenths = 0;
    i64 median_reps = 0;
    i64 p90_reps = 0;
    i64 outliers = 0;
    i64 score = 0;
};

ParsedLine lex_line(const std::string& line);
std::string check_keys(const Args& args,
    std::initializer_list<std::string> allowed,
    std::initializer_list<std::string> required);
IntArg read_int(const Args& args, const std::string& key, bool required,
    i64 fallback, i64 low, i64 high);
TextArg read_text(const Args& args, const std::string& key, bool required);
bool build_exercise(const std::string& ex_id, const std::string& name,
    const std::string& condition, i64 level, i64 reps, i64 hold, i64 impact,
    Exercise& out);

class Registry {
public:
    void add_exercise(const Exercise& item);
    const Exercise* get_exercise(const std::string& ex_id) const;
    void add_plan(const Enrollment& plan);
    const Enrollment* get_plan(const std::string& patient) const;
    void add_session(const Session& session);
    const std::vector<Session>& sessions_for(const std::string& patient) const;
    std::vector<Exercise> all_exercises() const;
    std::vector<Enrollment> all_plans() const;
    RegistryState snapshot() const;
    void restore(const RegistryState& frame);
    i64 session_total() const { return total_sessions_; }
private:
    std::unordered_map<std::string, Exercise> exercises_;
    std::unordered_map<std::string, Enrollment> plans_;
    std::unordered_map<std::string, std::vector<Session>> sessions_;
    i64 total_sessions_ = 0;
};

class Journal {
public:
    void record(const Registry& registry);
    std::string rollback(Registry& registry, i64 steps);
    std::size_t depth() const { return frames_.size(); }
private:
    std::vector<RegistryState> frames_;
    i64 transactions_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal)
        : registry_(registry), journal_(journal) {}
    std::string define(const Args& args);
    std::string enroll(const Args& args);
    std::string log_session(const Args& args);
    std::vector<std::string> alerts_for(const std::string& patient) const;
    Registry& registry() { return registry_; }
    Journal& journal() { return journal_; }
private:
    Registry& registry_;
    Journal& journal_;
};

Stats summarize(const Registry& registry, const std::string& patient);
std::string format_patient_report(const std::string& patient,
    const Stats& stats, std::size_t alerts);
std::string format_rank(std::size_t position, const std::string& patient,
    const Stats& stats);

std::vector<std::string> handle_filter(const Registry& registry,
    const Args& args);
std::vector<std::string> handle_leaderboard(const Registry& registry,
    const Args& args);
}
