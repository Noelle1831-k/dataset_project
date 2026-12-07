#ifndef TEAM_ENGINE_COMMON_HPP
#define TEAM_ENGINE_COMMON_HPP

#include <cstdint>
#include <initializer_list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Range, Exists, NotFound, Empty, Unknown };

struct Command {
    Status status = Status::Ok;
    std::string name;
    std::vector<std::pair<std::string, std::string>> args;
    std::string detail;
};

struct CommandResult {
    Status status = Status::Ok;
    std::string detail;
    std::vector<std::string> lines;
};

std::string status_name(Status status);
std::string error_line(Status status, const std::string& detail = "");

Command tokenize_line(const std::string& line);
const std::string* argument(const Command& command, const std::string& key);
bool accept_args(const Command& command, std::initializer_list<const char*> names,
                 std::string& detail);
bool decode_int(const std::string& text, i64& value);
Status validate_team(const std::string& value);
Status validate_league(const std::string& value);

struct Team {
    std::string name;
    std::string league;
    i64 matches = 0;
    i64 wins = 0;
    i64 draws = 0;
    i64 losses = 0;
    i64 goals = 0;
    i64 assists = 0;
    i64 shots = 0;
    i64 possession_sum = 0;
    i64 points = 0;
    std::string last = "NONE";
    std::vector<std::string> history;
};

Team make_team(const std::string& name, const std::string& league);
bool valid_result(const std::string& result);
void apply_match(Team& team, i64 goals, i64 assists, i64 shots, i64 possession,
                 const std::string& result, std::string& old_last);
void undo_match(Team& team, i64 goals, i64 assists, i64 shots, i64 possession,
                const std::string& result, const std::string& old_last);
bool metric_value(const Team& team, const std::string& metric, i64& value);
bool valid_metric(const std::string& metric);

class Registry {
public:
    void add(const Team& team);
    bool remove(const std::string& name);
    Team* get(const std::string& name);
    const Team* get(const std::string& name) const;
    bool has(const std::string& name) const;
    std::size_t size() const;
    std::vector<Team*> all();
    std::vector<const Team*> all() const;
    i64 point_total() const;

private:
    std::unordered_map<std::string, Team> teams_;
};

class JournalLog {
public:
    void record_create(const std::string& name);
    void record_update(const std::string& name, const std::string& old_league);
    void record_match(const std::string& name, i64 goals, i64 assists, i64 shots,
                      i64 possession, const std::string& result,
                      const std::string& old_last);
    std::size_t size() const;
    int rollback(Registry& registry, int steps);

private:
    struct Entry {
        std::string kind;
        std::string name;
        std::string old_league;
        std::string result;
        std::string old_last;
        i64 goals = 0;
        i64 assists = 0;
        i64 shots = 0;
        i64 possession = 0;
    };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Status register_team(const Command& command, std::string& output);
    Status amend_team(const Command& command, std::string& output);
    Status record_match(const Command& command, std::string& output);
    Status rollback(const Command& command, std::string& output);

private:
    Registry& registry_;
    JournalLog& journal_;
};

CommandResult filter_teams(const Registry& registry, const Command& command);
CommandResult leaderboard(const Registry& registry, const Command& command);
CommandResult build_report(const Registry& registry, const Command& command);
i64 average_possession(const Team& team);
i64 shot_accuracy_bp(const Team& team);

}  // namespace engine

#endif
