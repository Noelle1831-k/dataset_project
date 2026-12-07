#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::register_team(const Command& command, string& output) {
    string detail;
    if (!accept_args(command, {"team", "league"}, detail)) {
        output = detail;
        return Status::BadArg;
    }
    const string name = *argument(command, "team");
    const string league = *argument(command, "league");
    if (validate_team(name) != Status::Ok) {
        output = "team";
        return Status::BadArg;
    }
    if (validate_league(league) != Status::Ok) {
        output = "league";
        return Status::BadArg;
    }
    if (registry_.has(name)) {
        output = "team=" + name;
        return Status::Exists;
    }
    registry_.add(make_team(name, league));
    journal_.record_create(name);
    output = "OK REGISTER team=" + name + " league=" + league;
    return Status::Ok;
}

Status OperationEngine::amend_team(const Command& command, string& output) {
    string detail;
    if (!accept_args(command, {"team", "league"}, detail)) {
        output = detail;
        return Status::BadArg;
    }
    const string name = *argument(command, "team");
    const string league = *argument(command, "league");
    if (validate_team(name) != Status::Ok) {
        output = "team";
        return Status::BadArg;
    }
    if (validate_league(league) != Status::Ok) {
        output = "league";
        return Status::BadArg;
    }
    Team* team = registry_.get(name);
    if (team == nullptr) {
        output = "team=" + name;
        return Status::NotFound;
    }
    const string old_league = team->league;
    team->league = league;
    journal_.record_update(name, old_league);
    output = "OK AMEND team=" + name + " league=" + league;
    return Status::Ok;
}

Status OperationEngine::record_match(const Command& command, string& output) {
    string detail;
    if (!accept_args(command, {"team", "goals", "assists", "shots", "possession", "result"},
                     detail)) {
        output = detail;
        return Status::BadArg;
    }
    const string name = *argument(command, "team");
    if (validate_team(name) != Status::Ok) {
        output = "team";
        return Status::BadArg;
    }
    Team* team = registry_.get(name);
    if (team == nullptr) {
        output = "team=" + name;
        return Status::NotFound;
    }
    i64 goals = 0;
    i64 assists = 0;
    i64 shots = 0;
    i64 possession = 0;
    if (!decode_int(*argument(command, "goals"), goals)) {
        output = "goals";
        return Status::BadArg;
    }
    if (!decode_int(*argument(command, "assists"), assists)) {
        output = "assists";
        return Status::BadArg;
    }
    if (!decode_int(*argument(command, "shots"), shots)) {
        output = "shots";
        return Status::BadArg;
    }
    if (!decode_int(*argument(command, "possession"), possession)) {
        output = "possession";
        return Status::BadArg;
    }
    if (goals < 0 || goals > 99 || assists < 0 || assists > 99 ||
        shots < 0 || shots > 99 || possession < 0 || possession > 100) {
        output = goals < 0 || goals > 99 ? "goals" :
                 assists < 0 || assists > 99 ? "assists" :
                 shots < 0 || shots > 99 ? "shots" : "possession";
        return Status::Range;
    }
    const string result = *argument(command, "result");
    if (!valid_result(result)) {
        output = "result";
        return Status::BadArg;
    }
    if (goals > shots) {
        output = "goals>shots";
        return Status::BadArg;
    }
    string old_last;
    apply_match(*team, goals, assists, shots, possession, result, old_last);
    journal_.record_match(name, goals, assists, shots, possession, result, old_last);
    output = "OK RECORD team=" + name + " goals=" + to_string(goals) +
             " points=" + to_string(team->points) + " matches=" + to_string(team->matches);
    return Status::Ok;
}

Status OperationEngine::rollback(const Command& command, string& output) {
    string detail;
    if (!accept_args(command, {"steps"}, detail)) {
        output = detail;
        return Status::BadArg;
    }
    i64 steps = 0;
    if (!decode_int(*argument(command, "steps"), steps)) {
        output = "steps";
        return Status::BadArg;
    }
    if (steps < 1 || steps > 4096) {
        output = "steps";
        return Status::Range;
    }
    if (journal_.size() == 0) {
        return Status::Empty;
    }
    const int undone = journal_.rollback(registry_, static_cast<int>(steps));
    output = "OK ROLLBACK requested=" + to_string(steps) + " undone=" +
             to_string(undone) + " journal=" + to_string(journal_.size());
    return Status::Ok;
}

}  // namespace engine
