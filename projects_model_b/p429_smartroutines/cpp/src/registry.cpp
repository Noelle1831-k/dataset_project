#include "common.hpp"

using namespace std;

namespace engine {

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.exercises = exercises;
    state.profiles = profiles;
    state.routines = routines;
    state.logs = logs;
    return state;
}

void Registry::restore(const Snapshot &state) {
    exercises = state.exercises;
    profiles = state.profiles;
    routines = state.routines;
    logs = state.logs;
}

int Registry::add_exercise(const Exercise &exercise) {
    if (exercises.count(exercise.id) != 0) {
        throw ProtocolError("DUP");
    }
    exercises.emplace(exercise.id, exercise);
    return static_cast<int>(exercises.size());
}

Exercise Registry::update_exercise(const UpdatePatch &patch) {
    auto it = exercises.find(patch.id);
    if (it == exercises.end()) {
        throw ProtocolError("NOTFOUND");
    }
    Exercise saved = it->second;
    saved.minutes = patch.minutes;
    saved.intensity = patch.intensity;
    saved.equip = patch.equip;
    it->second = saved;
    return saved;
}

void Registry::put_profile(const Profile &profile) {
    profiles[profile.uid] = profile;
}

const Profile &Registry::get_profile(const string &uid) const {
    auto it = profiles.find(uid);
    if (it == profiles.end()) {
        throw ProtocolError("NOPROFILE");
    }
    return it->second;
}

void Registry::add_routine(const Routine &routine) {
    if (routines.count(routine.rid) != 0) {
        throw ProtocolError("DUP");
    }
    routines.emplace(routine.rid, routine);
}

const Routine &Registry::get_routine(const string &rid) const {
    auto it = routines.find(rid);
    if (it == routines.end()) {
        throw ProtocolError("NOTFOUND");
    }
    return it->second;
}

void Registry::add_log(const LogEntry &entry) {
    logs.push_back(entry);
}

vector<LogEntry> Registry::user_logs(const string &uid) const {
    vector<LogEntry> picked;
    for (const LogEntry &entry : logs) {
        if (entry.uid == uid) {
            picked.push_back(entry);
        }
    }
    return picked;
}

vector<Routine> Registry::user_routines(const string &uid) const {
    vector<Routine> picked;
    for (const auto &cell : routines) {
        if (cell.second.uid == uid) {
            picked.push_back(cell.second);
        }
    }
    return picked;
}

vector<Exercise> Registry::exercises_for(const string &muscle, i64 maxmin) const {
    vector<Exercise> picked;
    for (const auto &cell : exercises) {
        const Exercise &ex = cell.second;
        if (ex.muscle == muscle && ex.minutes <= maxmin) {
            picked.push_back(ex);
        }
    }
    sort(picked.begin(), picked.end(), [](const Exercise &a, const Exercise &b) {
        if (a.minutes != b.minutes) {
            return a.minutes < b.minutes;
        }
        return a.id < b.id;
    });
    return picked;
}

map<string, LeaderRow> Registry::totals_by_user() const {
    map<string, LeaderRow> totals;
    for (const LogEntry &entry : logs) {
        LeaderRow &cell = totals[entry.uid];
        cell.uid = entry.uid;
        cell.score += entry.score;
        cell.minutes += entry.minutes;
        cell.logs += 1;
    }
    return totals;
}

}  // namespace engine
