#include "app.h"

void init_state(State *st) {
    st->user_count = 0;
    st->exercise_count = 0;
    st->log_count = 0;
    memset(st->users, 0, sizeof(st->users));
    memset(st->exercises, 0, sizeof(st->exercises));
    memset(st->logs, 0, sizeof(st->logs));
}

User *find_user(State *st, const char *uid) {
    for (int i = 0; i < st->user_count; i++) {
        if (strcmp(st->users[i].uid, uid) == 0) {
            return &st->users[i];
        }
    }
    return NULL;
}

Exercise *find_exercise(State *st, const char *eid) {
    for (int i = 0; i < st->exercise_count; i++) {
        if (strcmp(st->exercises[i].eid, eid) == 0) {
            return &st->exercises[i];
        }
    }
    return NULL;
}

User *add_user(State *st, const char *uid, int level) {
    if (st->user_count >= MAX_USERS) {
        return NULL;
    }
    User *user = &st->users[st->user_count];
    memset(user, 0, sizeof(User));
    copy_text(user->uid, uid, MAX_IDENT + 1);
    user->level = level;
    st->user_count += 1;
    return user;
}

Exercise *add_exercise(State *st, const char *eid, int skill, int difficulty) {
    if (st->exercise_count >= MAX_EXERCISES) {
        return NULL;
    }
    Exercise *ex = &st->exercises[st->exercise_count];
    memset(ex, 0, sizeof(Exercise));
    copy_text(ex->eid, eid, MAX_IDENT + 1);
    ex->skill = skill;
    ex->difficulty = difficulty;
    ex->base = difficulty * 10;
    st->exercise_count += 1;
    return ex;
}

bool drop_last_user(State *st) {
    if (st->user_count == 0) {
        return false;
    }
    st->user_count -= 1;
    return true;
}

bool drop_last_exercise(State *st) {
    if (st->exercise_count == 0) {
        return false;
    }
    st->exercise_count -= 1;
    return true;
}

bool append_log(State *st, const LogRecord *rec) {
    if (st->log_count >= MAX_LOGS) {
        return false;
    }
    st->logs[st->log_count] = *rec;
    st->log_count += 1;
    return true;
}

bool drop_last_log(State *st, LogRecord *out) {
    if (st->log_count == 0) {
        return false;
    }
    st->log_count -= 1;
    *out = st->logs[st->log_count];
    return true;
}

int recompute_best(const State *st, const char *uid) {
    int best = 0;
    for (int i = 0; i < st->log_count; i++) {
        const LogRecord *rec = &st->logs[i];
        if (strcmp(rec->uid, uid) == 0 && rec->score > best) {
            best = rec->score;
        }
    }
    return best;
}

long long total_points(const State *st) {
    long long total = 0;
    for (int i = 0; i < st->user_count; i++) {
        total += st->users[i].points;
    }
    return total;
}
