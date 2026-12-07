#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string report_line(const Team& team) {
    return "REPORT team=" + team.name + " league=" + team.league +
           " matches=" + to_string(team.matches) + " wins=" + to_string(team.wins) +
           " draws=" + to_string(team.draws) + " losses=" + to_string(team.losses) +
           " goals=" + to_string(team.goals) + " assists=" + to_string(team.assists) +
           " shots=" + to_string(team.shots) + " points=" + to_string(team.points) +
           " poss_avg=" + to_string(average_possession(team)) +
           " acc_bp=" + to_string(shot_accuracy_bp(team)) + " last=" + team.last;
}

string compare_leader(const Team& left, const Team& right) {
    const i64 left_values[] = {left.points, left.goals, average_possession(left),
                               shot_accuracy_bp(left)};
    const i64 right_values[] = {right.points, right.goals, average_possession(right),
                                shot_accuracy_bp(right)};
    for (int index = 0; index < 4; ++index) {
        if (left_values[index] > right_values[index]) {
            return left.name;
        }
        if (left_values[index] < right_values[index]) {
            return right.name;
        }
    }
    return "TIE";
}

}  // namespace

namespace engine {

i64 average_possession(const Team& team) {
    return team.matches == 0 ? 0 : team.possession_sum / team.matches;
}

i64 shot_accuracy_bp(const Team& team) {
    return team.shots == 0 ? 0 : team.goals * 10000 / team.shots;
}

CommandResult build_report(const Registry& registry, const Command& command) {
    CommandResult result;
    if (argument(command, "team") == nullptr) {
        result.status = Status::BadArg;
        result.detail = "team";
        return result;
    }
    for (const auto& item : command.args) {
        if (item.first != "team" && item.first != "vs") {
            result.status = Status::BadArg;
            result.detail = item.first;
            return result;
        }
    }
    const string name = *argument(command, "team");
    if (validate_team(name) != Status::Ok) {
        result.status = Status::BadArg;
        result.detail = "team";
        return result;
    }
    const Team* team = registry.get(name);
    if (team == nullptr) {
        result.status = Status::NotFound;
        result.detail = "team=" + name;
        return result;
    }
    result.lines.push_back(report_line(*team));
    if (argument(command, "vs") == nullptr) {
        return result;
    }
    const string other_name = *argument(command, "vs");
    if (validate_team(other_name) != Status::Ok) {
        result.status = Status::BadArg;
        result.detail = "vs";
        return result;
    }
    const Team* other = registry.get(other_name);
    if (other == nullptr) {
        result.status = Status::NotFound;
        result.detail = "team=" + other_name;
        return result;
    }
    const string leader = compare_leader(*team, *other);
    result.lines.push_back(
        "COMPARE team=" + team->name + " vs=" + other->name +
        " points=" + to_string(team->points) + ":" + to_string(other->points) +
        " goals=" + to_string(team->goals) + ":" + to_string(other->goals) +
        " poss_avg=" + to_string(average_possession(*team)) + ":" +
        to_string(average_possession(*other)) +
        " acc_bp=" + to_string(shot_accuracy_bp(*team)) + ":" +
        to_string(shot_accuracy_bp(*other)) + " leader=" + leader);
    return result;
}

}  // namespace engine
