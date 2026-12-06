#include "app.h"

static const char *ERR_DUP_USER = "ERR DUP_USER";
static const char *ERR_NO_USER = "ERR NO_USER";

int clamp_score(int value) {
    if (value < SCORE_MIN) {
        return SCORE_MIN;
    }
    if (value > SCORE_MAX) {
        return SCORE_MAX;
    }
    return value;
}

const char *create_user(Store *store, History *history, const char *uid, const char *name) {
    if (store_find(store, uid) >= 0) {
        return ERR_DUP_USER;
    }
    User user;
    user_init(&user, uid, name);
    store_insert(store, &user);
    User blank;
    user_init(&blank, uid, name);
    blank.scores[0] = 0;
    history_record(history, uid, 0, &blank);
    return NULL;
}

const char *apply_score(Store *store, History *history, const char *uid, int skill, long long delta, int *out) {
    int where = store_find(store, uid);
    if (where < 0) {
        return ERR_NO_USER;
    }
    User *user = &store->items[where];
    history_record(history, uid, 1, user);
    int next = clamp_score(user->scores[skill] + (int)delta);
    user->scores[skill] = next;
    *out = next;
    return NULL;
}

const char *apply_log(Store *store, History *history, const char *uid, int skill, long long minutes, int *out) {
    int where = store_find(store, uid);
    if (where < 0) {
        return ERR_NO_USER;
    }
    User *user = &store->items[where];
    history_record(history, uid, 1, user);
    int gain = (int)(minutes / 10);
    int next = clamp_score(user->scores[skill] + gain);
    user->scores[skill] = next;
    user->xp += minutes;
    user->minutes += minutes;
    *out = next;
    return NULL;
}

const char *set_goal(Store *store, History *history, const char *uid, int skill, long long target) {
    int where = store_find(store, uid);
    if (where < 0) {
        return ERR_NO_USER;
    }
    User *user = &store->items[where];
    history_record(history, uid, 1, user);
    user->goals[skill] = (int)target;
    return NULL;
}

const char *delete_user(Store *store, History *history, const char *uid, char *out_name, int out_size) {
    int where = store_find(store, uid);
    if (where < 0) {
        return ERR_NO_USER;
    }
    User *user = &store->items[where];
    history_record(history, uid, 1, user);
    snprintf(out_name, (size_t)out_size, "%s", user->name);
    store_drop(store, uid);
    return NULL;
}

int goal_ready(const User *user, int skill) {
    if (user->goals[skill] <= 0) {
        return 0;
    }
    if (user->scores[skill] >= user->goals[skill]) {
        return 1;
    }
    return 0;
}

int ready_count(const User *user) {
    int hits = 0;
    for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
        hits += goal_ready(user, skill);
    }
    return hits;
}

int is_active(const User *user, int skill) {
    if (user->scores[skill] >= SCORE_READY) {
        return 1;
    }
    return 0;
}
