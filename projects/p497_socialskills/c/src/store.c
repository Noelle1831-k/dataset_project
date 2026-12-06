#include "app.h"

void user_init(User *user, const char *uid, const char *name) {
    memset(user, 0, sizeof(User));
    snprintf(user->uid, sizeof(user->uid), "%s", uid);
    snprintf(user->name, sizeof(user->name), "%s", name);
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        user->scores[col] = BASE_SCORE;
        user->goals[col] = 0;
    }
    user->xp = 0;
    user->minutes = 0;
}

void user_copy(User *dst, const User *src) {
    memcpy(dst, src, sizeof(User));
}

int user_total(const User *user) {
    int total = 0;
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        total += user->scores[col];
    }
    return total;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_find(const Store *store, const char *uid) {
    for (int pos = 0; pos < store->count; pos += 1) {
        if (strcmp(store->items[pos].uid, uid) == 0) {
            return pos;
        }
    }
    return -1;
}

int store_insert(Store *store, const User *user) {
    if (store_find(store, user->uid) >= 0) {
        return 0;
    }
    if (store->count >= MAX_USERS) {
        return 0;
    }
    user_copy(&store->items[store->count], user);
    store->count += 1;
    return 1;
}

int store_drop(Store *store, const char *uid) {
    int where = store_find(store, uid);
    if (where < 0) {
        return 0;
    }
    for (int pos = where; pos + 1 < store->count; pos += 1) {
        user_copy(&store->items[pos], &store->items[pos + 1]);
    }
    store->count -= 1;
    return 1;
}

void store_restore(Store *store, const char *uid, int present, const User *user) {
    store_drop(store, uid);
    if (present) {
        store_insert(store, user);
    }
}
