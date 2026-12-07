#include "app.hpp"

#include <string>

using namespace std;

const size_t MAX_HISTORY = 2000;

void record_history(Environment &env) {
    env.history.push_back(snapshot_environment(env));
    if (env.history.size() > MAX_HISTORY) {
        env.history.erase(env.history.begin());
    }
}

void undo_history(Environment &env, i64 count) {
    if (count > static_cast<i64>(env.history.size())) {
        throw ParseError("HISTORY");
    }
    for (i64 index = 0; index < count; index += 1) {
        Snapshot snapshot = env.history.back();
        env.history.pop_back();
        restore_environment(env, snapshot);
    }
}

string handle_undo(const vector<string> &tokens, App &app) {
    if (tokens.size() != 2) {
        throw ParseError("SYNTAX");
    }
    string env_id = parse_id(tokens[0]);
    Environment *env = get_env(app, env_id);
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    i64 count = parse_int(tokens[1], 1, 2000);
    undo_history(*env, count);
    return "OK UNDO " + env->id + " " + to_string(env->tick) + " " +
        to_string(env->history.size());
}
