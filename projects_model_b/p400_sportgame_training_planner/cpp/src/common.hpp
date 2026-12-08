#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <unordered_map>
#include <initializer_list>

namespace engine {
using i64 = long long;
using FieldMap = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, State, Cap };
enum class LexResult { Blank, Ok, Syntax };

struct LexCommand {
    std::string command;
    FieldMap fields;
    bool blank = false;
};

struct Athlete {
    std::string id;
    std::string sport;
    std::string equipment;
    i64 total = 0;
    int fatigue = 0;
    int completed = 0;
};

struct Plan {
    std::string id;
    std::string athleteId;
    std::string goal;
    int sets = 0;
    int reps = 0;
    i64 target = 0;
    std::string status;
    i64 score = 0;
};

struct Snapshot {
    std::string athleteId;
    std::string planId;
    i64 total = 0;
    int fatigue = 0;
    int completed = 0;
    bool used = false;
};

struct Registry {
    std::unordered_map<std::string, Athlete> athletes;
    std::unordered_map<std::string, Plan> plans;
    int nextPlan = 1;
};

struct Journal {
    std::vector<Snapshot> entries;
};

struct Summary {
    i64 sessions = 0;
    i64 total = 0;
    i64 average = 0;
    i64 best = 0;
    i64 median = 0;
    std::string band;
};

LexResult lex_parse(const std::string &line, LexCommand &out);
bool lex_require(const FieldMap &fields,
                 std::initializer_list<const char *> required,
                 std::initializer_list<const char *> optional = {});
const std::string *lex_get(const FieldMap &fields, const std::string &key);
bool lex_parse_int(const std::string &raw, i64 &value, i64 low, i64 high);
bool lex_decode_int(const FieldMap &fields, const std::string &key,
                    i64 low, i64 high, i64 &value);

bool dom_valid_athlete_id(const std::string &value);
bool dom_is_sport(const std::string &value);
bool dom_is_equipment(const std::string &value);
bool dom_is_goal(const std::string &value);
i64 dom_plan_target(i64 minutes, i64 readiness);
Athlete dom_build_athlete(const std::string &id, const std::string &sport,
                          const std::string &equipment);
Plan dom_build_plan(const std::string &planId, const std::string &athleteId,
                    const std::string &goal, i64 readiness, i64 minutes,
                    const std::string &equipment);

void reg_add_athlete(Registry &registry, const Athlete &athlete);
Athlete *reg_find_athlete(Registry &registry, const std::string &id);
Plan *reg_find_plan(Registry &registry, const std::string &id);
std::string reg_issue_plan_id(Registry &registry);
void reg_add_plan(Registry &registry, const Plan &plan);
int reg_pending_count(const Registry &registry, const std::string &athleteId);
std::vector<Plan> reg_completed_plans(const Registry &registry,
                                      const std::string &athleteId);
std::vector<Athlete> reg_all_athletes(const Registry &registry);

Status ops_init(Registry &registry, const LexCommand &cmd, std::string &line);
Status ops_plan(Registry &registry, const LexCommand &cmd, std::string &line);
Status ops_complete(Registry &registry, Journal &journal, const LexCommand &cmd,
                    std::string &line);
Status ops_rollback(Registry &registry, Journal &journal, const LexCommand &cmd,
                    std::string &line);
Status ops_inspect(Registry &registry, const LexCommand &cmd, std::string &line);

bool jrn_record(Journal &journal, const Athlete &athlete,
                const std::string &planId);
std::vector<Snapshot> jrn_take_last(Journal &journal,
                                    const std::string &athleteId, int steps);
void jrn_replay(Athlete &athlete, const std::vector<Snapshot> &snapshots,
                Registry &registry);

std::vector<Athlete> srch_top_k(const std::vector<Athlete> &athletes, int limit,
                                const std::string &sport);
std::vector<Athlete> srch_range_scan(const std::vector<Athlete> &athletes,
                                     i64 lowTotal, i64 highTotal);
bool srch_before(const Athlete &left, const Athlete &right);

std::string met_band_for_total(i64 total);
Summary met_evaluate(const Athlete &athlete, const std::vector<Plan> &plans);
std::string met_report(const Athlete &athlete, const std::vector<Plan> &plans);
std::vector<std::string> met_leaderboard(const std::vector<Athlete> &rows);
}
