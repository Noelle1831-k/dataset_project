#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(Registry));
    registry->count = 0;
    registry->mutations = 0;
}

int reg_find(const Registry *registry, const char *uid) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->users[i].uid, uid) == 0) return i;
    }
    return -1;
}

int reg_has(const Registry *registry, const char *uid) {
    return reg_find(registry, uid) >= 0;
}

User *reg_get(Registry *registry, const char *uid, StatusCode *status) {
    int index = reg_find(registry, uid);
    if (index < 0) {
        *status = ST_NOUSER;
        return NULL;
    }
    *status = ST_OK;
    return &registry->users[index];
}

const User *reg_at(const Registry *registry, const char *uid, StatusCode *status) {
    int index = reg_find(registry, uid);
    if (index < 0) {
        *status = ST_NOUSER;
        return NULL;
    }
    *status = ST_OK;
    return &registry->users[index];
}

StatusCode reg_add(Registry *registry, const User *user) {
    if (registry->count >= MAX_USERS) return ST_LIMIT;
    registry->users[registry->count] = *user;
    registry->count += 1;
    registry->mutations += 1;
    return ST_OK;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

i64 reg_total_points(const Registry *registry) {
    int i;
    i64 total = 0;
    for (i = 0; i < registry->count; ++i) total += dom_total_points(&registry->users[i]);
    return total;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    int i;
    snapshot->count = registry->count;
    for (i = 0; i < registry->count; ++i) snapshot->users[i] = registry->users[i];
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    int i;
    registry->count = snapshot->count;
    for (i = 0; i < snapshot->count; ++i) registry->users[i] = snapshot->users[i];
    registry->mutations += 1;
}
