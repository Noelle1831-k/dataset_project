#include "app.h"

int record_history(Environment *env) {
    if (env->history_count >= MAX_HISTORY) {
        free_snapshot(&env->history[0]);
        int remaining = env->history_count - 1;
        if (remaining > 0) {
            memmove(&env->history[0], &env->history[1],
                    (size_t)remaining * sizeof(Snapshot));
        }
        env->history_count -= 1;
    }
    Snapshot *slot = &env->history[env->history_count];
    if (snapshot_environment(env, slot) != 0) {
        return 1;
    }
    env->history_count += 1;
    return 0;
}

const char *handle_undo(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out) {
    if (count != 2) {
        return "SYNTAX";
    }
    char env_id[ID_SIZE];
    const char *error = parse_id(tokens[0], env_id);
    if (error != NULL) {
        return error;
    }
    Environment *env = get_env(app, env_id);
    if (env == NULL) {
        return "NO_ENV";
    }
    long long undo_count;
    error = parse_i64(tokens[1], 1, 2000, &undo_count);
    if (error != NULL) {
        return error;
    }
    if (undo_count > env->history_count) {
        return "HISTORY";
    }
    for (long long index = 0; index < undo_count; index += 1) {
        Snapshot snapshot = env->history[env->history_count - 1];
        env->history_count -= 1;
        restore_environment(env, &snapshot);
        free_snapshot(&snapshot);
    }
    buffer_line(out, "OK UNDO %s %lld %d", env->id, env->tick,
                env->history_count);
    return NULL;
}
