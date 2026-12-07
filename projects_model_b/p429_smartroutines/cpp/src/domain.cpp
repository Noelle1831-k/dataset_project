#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> GOALS = {"strength", "cardio", "mobility"};
const vector<string> EQUIPS = {"none", "bands", "dumbbell", "bike"};
const vector<string> MUSCLES = {"legs", "core", "arms", "back", "cardio"};

int int_field(const string &text, int low, int high) {
    i64 value = 0;
    if (!lex_parse_int(text, value)) {
        throw ProtocolError("TYPE");
    }
    if (!lex_in_range(value, low, high)) {
        throw ProtocolError("RANGE");
    }
    return static_cast<int>(value);
}

string equip_field(const string &text) {
    string equip = lex_parse_enum(text, EQUIPS);
    if (equip.empty()) {
        throw ProtocolError("TYPE");
    }
    return equip;
}

bool goal_match(const string &goal, const string &muscle) {
    if (goal == "strength") {
        return muscle == "legs" || muscle == "arms" || muscle == "back";
    }
    if (goal == "cardio") {
        return muscle == "cardio" || muscle == "legs";
    }
    return muscle == "core" || muscle == "back";
}

}  // namespace

Exercise dom_build_exercise(const vector<string> &args) {
    Exercise ex;
    ex.id = lex_parse_id(args[0]);
    ex.name = lex_parse_name(args[1]);
    ex.muscle = lex_parse_enum(args[2], MUSCLES);
    if (ex.id.empty() || ex.name.empty() || ex.muscle.empty()) {
        throw ProtocolError("TYPE");
    }
    ex.minutes = int_field(args[3], 1, 120);
    ex.intensity = int_field(args[4], 1, 5);
    ex.equip = equip_field(args[5]);
    return ex;
}

UpdatePatch dom_build_update(const vector<string> &args) {
    UpdatePatch patch;
    patch.id = lex_parse_id(args[0]);
    if (patch.id.empty()) {
        throw ProtocolError("TYPE");
    }
    patch.minutes = int_field(args[1], 1, 120);
    patch.intensity = int_field(args[2], 1, 5);
    patch.equip = equip_field(args[3]);
    return patch;
}

Profile dom_build_profile(const vector<string> &args) {
    Profile profile;
    profile.uid = lex_parse_id(args[0]);
    if (profile.uid.empty()) {
        throw ProtocolError("TYPE");
    }
    profile.level = int_field(args[1], 1, 5);
    profile.goal = lex_parse_enum(args[2], GOALS);
    if (profile.goal.empty()) {
        throw ProtocolError("TYPE");
    }
    profile.minutes = int_field(args[3], 10, 600);
    profile.equip = equip_field(args[4]);
    return profile;
}

LogArgs dom_build_log_args(const vector<string> &args) {
    LogArgs log;
    log.uid = lex_parse_id(args[0]);
    log.rid = lex_parse_id(args[1]);
    if (log.uid.empty() || log.rid.empty()) {
        throw ProtocolError("TYPE");
    }
    log.minutes = int_field(args[2], 1, 300);
    log.effort = int_field(args[3], 1, 5);
    return log;
}

int dom_target_intensity(const Profile &profile) {
    if (profile.goal == "strength") {
        return profile.level;
    }
    if (profile.goal == "cardio") {
        return min(5, profile.level + 1);
    }
    return 2;
}

Routine dom_build_routine(const string &rid, const Profile &profile,
                          const vector<Exercise> &library) {
    vector<Exercise> eligible;
    int limit = min(5, profile.level + 1);
    int target = dom_target_intensity(profile);
    for (const Exercise &ex : library) {
        if (ex.equip != "none" && ex.equip != profile.equip) {
            continue;
        }
        if (ex.intensity > limit) {
            continue;
        }
        eligible.push_back(ex);
    }
    if (eligible.empty()) {
        throw ProtocolError("NOEXERCISE");
    }
    sort(eligible.begin(), eligible.end(), [&](const Exercise &a, const Exercise &b) {
        int match_a = goal_match(profile.goal, a.muscle) ? 0 : 1;
        int match_b = goal_match(profile.goal, b.muscle) ? 0 : 1;
        if (match_a != match_b) {
            return match_a < match_b;
        }
        int delta_a = abs(a.intensity - target);
        int delta_b = abs(b.intensity - target);
        if (delta_a != delta_b) {
            return delta_a < delta_b;
        }
        if (a.minutes != b.minutes) {
            return a.minutes < b.minutes;
        }
        return a.id < b.id;
    });
    Routine routine;
    routine.rid = rid;
    routine.uid = profile.uid;
    map<string, i64> loads;
    int total = 0;
    for (const Exercise &ex : eligible) {
        if (routine.entries.size() >= 6) {
            break;
        }
        if (total + ex.minutes > profile.minutes) {
            continue;
        }
        routine.entries.push_back(ex.id);
        total += ex.minutes;
        loads[ex.muscle] += static_cast<i64>(ex.minutes) * ex.intensity;
    }
    if (routine.entries.empty()) {
        throw ProtocolError("RANGE");
    }
    i64 best = -1;
    for (const auto &cell : loads) {
        if (cell.second > best ||
            (cell.second == best && (routine.focus.empty() || cell.first < routine.focus))) {
            best = cell.second;
            routine.focus = cell.first;
        }
    }
    routine.minutes = total;
    i64 total_load = 0;
    for (const auto &cell : loads) {
        total_load += cell.second;
    }
    routine.load = static_cast<int>(total_load);
    return routine;
}

}  // namespace engine
