#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> MUSCLES = {"legs", "core", "arms", "back", "cardio"};

string join_id(const string &verb, const string &id) {
    return "OK " + verb + " id=" + id;
}

}  // namespace

vector<string> OperationEngine::apply_add(const vector<string> &args) {
    Exercise exercise = dom_build_exercise(args);
    if (registry_.exercises.count(exercise.id) != 0) {
        throw ProtocolError("DUP");
    }
    journal_.record();
    int total = registry_.add_exercise(exercise);
    return {join_id("ADD", exercise.id) + " total=" + to_string(total)};
}

vector<string> OperationEngine::apply_update(const vector<string> &args) {
    UpdatePatch patch = dom_build_update(args);
    if (registry_.exercises.count(patch.id) == 0) {
        throw ProtocolError("NOTFOUND");
    }
    journal_.record();
    Exercise saved = registry_.update_exercise(patch);
    return {"OK UPDATE id=" + saved.id + " minutes=" + to_string(saved.minutes) +
            " intensity=" + to_string(saved.intensity)};
}

vector<string> OperationEngine::apply_profile(const vector<string> &args) {
    Profile profile = dom_build_profile(args);
    journal_.record();
    registry_.put_profile(profile);
    return {"OK PROFILE uid=" + profile.uid + " level=" + to_string(profile.level) +
            " goal=" + profile.goal + " budget=" + to_string(profile.minutes)};
}

vector<string> OperationEngine::apply_gen(const vector<string> &args) {
    string uid = lex_parse_id(args[0]);
    string rid = lex_parse_id(args[1]);
    if (uid.empty() || rid.empty()) {
        throw ProtocolError("TYPE");
    }
    const Profile &profile = registry_.get_profile(uid);
    if (registry_.routines.count(rid) != 0) {
        throw ProtocolError("DUP");
    }
    vector<Exercise> library;
    for (const auto &cell : registry_.exercises) {
        library.push_back(cell.second);
    }
    Routine routine = dom_build_routine(rid, profile, library);
    journal_.record();
    registry_.add_routine(routine);
    return {"OK GEN rid=" + routine.rid + " uid=" + routine.uid +
            " entries=" + to_string(routine.entries.size()) +
            " minutes=" + to_string(routine.minutes) +
            " load=" + to_string(routine.load) + " focus=" + routine.focus};
}

vector<string> OperationEngine::apply_filter(const vector<string> &args) {
    string muscle = lex_parse_enum(args[0], MUSCLES);
    if (muscle.empty()) {
        throw ProtocolError("TYPE");
    }
    i64 maxmin = 0;
    if (!lex_parse_int(args[1], maxmin)) {
        throw ProtocolError("TYPE");
    }
    if (!lex_in_range(maxmin, 1, 120)) {
        throw ProtocolError("RANGE");
    }
    return met_render_filter(srch_filter(registry_, muscle, maxmin));
}

vector<string> OperationEngine::apply_log(const vector<string> &args) {
    LogArgs log = dom_build_log_args(args);
    registry_.get_profile(log.uid);
    const Routine &routine = registry_.get_routine(log.rid);
    if (routine.uid != log.uid) {
        throw ProtocolError("MISMATCH");
    }
    i64 score = met_score(log.minutes, log.effort, routine.minutes);
    journal_.record();
    registry_.add_log(LogEntry{log.uid, log.rid, log.minutes, log.effort,
                               static_cast<int>(score)});
    return {"OK LOG uid=" + log.uid + " rid=" + log.rid + " score=" +
            to_string(score) + " total=" + to_string(registry_.log_count())};
}

vector<string> OperationEngine::apply_report(const vector<string> &args) {
    string uid = lex_parse_id(args[0]);
    if (uid.empty()) {
        throw ProtocolError("TYPE");
    }
    return {met_report(registry_, uid)};
}

vector<string> OperationEngine::apply_leaderboard(const vector<string> &args) {
    i64 k = 0;
    if (!lex_parse_int(args[0], k)) {
        throw ProtocolError("TYPE");
    }
    if (!lex_in_range(k, 1, 10)) {
        throw ProtocolError("RANGE");
    }
    return met_render_leaderboard(srch_leaderboard(registry_, k));
}

vector<string> OperationEngine::apply_rollback(const vector<string> &args) {
    i64 steps = 0;
    if (!lex_parse_int(args[0], steps)) {
        throw ProtocolError("TYPE");
    }
    if (!lex_in_range(steps, 1, 50)) {
        throw ProtocolError("RANGE");
    }
    if (!journal_.can_undo(steps)) {
        throw ProtocolError("RANGE");
    }
    int remaining = journal_.undo(steps);
    return {"OK ROLLBACK restored=" + to_string(steps) + " depth=" +
            to_string(remaining)};
}

}  // namespace engine
