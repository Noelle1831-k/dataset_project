#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
void Engine::record(const string &label) {
    step += 1;
    journal.push(registry, label, step);
}

vector<string> Engine::cmd_register(const Line &line) {
    Client client = build_client(line);
    if (registry.clients.count(client.id) > 0) throw CliError(Err::Dup);
    string id = client.id;
    string goal = goal_name(client.goal);
    record("REGISTER");
    registry.clients[id] = client;
    return {"OK REGISTER id=" + id + " goal=" + goal + " users=" + to_string(registry.client_count())};
}

vector<string> Engine::cmd_addex(const Line &line) {
    Exercise exercise = build_exercise(line);
    if (registry.exercises.count(exercise.id) > 0) throw CliError(Err::Dup);
    string id = exercise.id;
    record("ADDEX");
    registry.exercises[id] = exercise;
    return {"OK ADDEX id=" + id + " count=" + to_string(registry.exercise_count())};
}

vector<string> Engine::cmd_removeex(const Line &line) {
    require_keys(line, {"id"});
    string id = parse_id(line, "id");
    if (registry.exercises.count(id) == 0) throw CliError(Err::NotFound);
    record("REMOVEEX");
    registry.exercises.erase(id);
    return {"OK REMOVEEX id=" + id + " count=" + to_string(registry.exercise_count())};
}

vector<string> Engine::cmd_plan(const Line &line) {
    require_keys(line, {"id", "weeks", "days"});
    string id = parse_id(line, "id");
    int weeks = static_cast<int>(parse_int(line, "weeks", 1, 4));
    int days = static_cast<int>(parse_int(line, "days", 1, 5));
    auto found = registry.clients.find(id);
    if (found == registry.clients.end()) throw CliError(Err::NotFound);
    Client &client = found->second;
    vector<const Exercise *> pool = registry.usable(client);
    if (pool.empty()) throw CliError(Err::NoExercises);
    const vector<Muscle> &cycle = focus_cycle(client.goal);
    int sets = 0;
    int reps = 0;
    prescription(client.goal, sets, reps);
    vector<string> lines;
    lines.push_back("PLAN user=" + id + " weeks=" + to_string(weeks) + " days=" + to_string(days)
                    + " pool=" + to_string(pool.size()));
    i64 total = 0;
    for (int index = 0; index < weeks * days; ++index) {
        int week = index / days + 1;
        int day = index % days + 1;
        Muscle focus = cycle[static_cast<size_t>(index) % cycle.size()];
        vector<const Exercise *> ranked = pool;
        sort(ranked.begin(), ranked.end(), [focus](const Exercise *left, const Exercise *right) {
            bool left_match = left->muscle == focus;
            bool right_match = right->muscle == focus;
            if (left_match != right_match) return left_match;
            if (left->dur != right->dur) return left->dur > right->dur;
            return left->id < right->id;
        });
        size_t take = min<size_t>(3, ranked.size());
        int minutes = 0;
        string names;
        for (size_t i = 0; i < take; ++i) {
            if (i > 0) names += ",";
            names += ranked[i]->id;
            minutes += ranked[i]->dur;
        }
        total += minutes;
        lines.push_back("DAY w=" + to_string(week) + " d=" + to_string(day)
                        + " focus=" + muscle_name(focus) + " ex=" + names
                        + " min=" + to_string(minutes) + " sets=" + to_string(sets)
                        + " reps=" + to_string(reps));
    }
    lines.push_back("OK PLAN user=" + id + " days=" + to_string(weeks * days)
                    + " total=" + to_string(total) + " pool=" + to_string(pool.size()));
    record("PLAN");
    client.has_plan = true;
    client.plan_weeks = weeks;
    client.plan_days = days;
    client.plan_total = total;
    return lines;
}

vector<string> Engine::cmd_log(const Line &line) {
    require_keys(line, {"id", "ex", "reps", "load"});
    string id = parse_id(line, "id");
    string exercise_id = parse_id(line, "ex");
    int reps = static_cast<int>(parse_int(line, "reps", 1, 50));
    int load = static_cast<int>(parse_int(line, "load", 0, 500));
    auto client_at = registry.clients.find(id);
    if (client_at == registry.clients.end()) throw CliError(Err::NotFound);
    auto exercise_at = registry.exercises.find(exercise_id);
    if (exercise_at == registry.exercises.end()) throw CliError(Err::NotFound);
    if (!compatible(client_at->second, exercise_at->second)) throw CliError(Err::NotEligible);
    i64 volume = static_cast<i64>(reps) * static_cast<i64>(load);
    record("LOG");
    Client &client = client_at->second;
    client.sessions.push_back(volume);
    if (static_cast<int>(client.sessions.size()) > MAX_SESSIONS) client.sessions.erase(client.sessions.begin());
    client.count += 1;
    client.total += volume;
    client.best = max(client.best, volume);
    client.muscles[static_cast<int>(exercise_at->second.muscle)] += volume;
    return {"OK LOG user=" + id + " ex=" + exercise_id + " volume=" + to_string(volume)
            + " sessions=" + to_string(client.count) + " total=" + to_string(client.total)};
}

vector<string> Engine::cmd_rollback(const Line &line) {
    require_keys(line, {});
    Snapshot entry;
    if (!journal.pop(entry)) throw CliError(Err::NoHistory);
    registry = entry.state;
    return {"OK ROLLBACK step=" + to_string(entry.step) + " depth=" + to_string(journal.depth())};
}
}
