#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

User *reg_find(Registry *registry, const char *uid) {
    for (int i = 0; i < registry->nusers; ++i) {
        if (strcmp(registry->users[i].uid, uid) == 0) return &registry->users[i];
    }
    return NULL;
}

bool reg_add(Registry *registry, const User *user) {
    if (registry->nusers >= MAX_USERS || reg_find(registry, user->uid) != NULL) return false;
    registry->users[registry->nusers++] = *user;
    return true;
}

bool reg_remove(Registry *registry, const char *uid) {
    int found = -1;
    for (int i = 0; i < registry->nusers; ++i) {
        if (strcmp(registry->users[i].uid, uid) == 0) found = i;
    }
    if (found < 0) return false;
    for (int i = found + 1; i < registry->nusers; ++i) {
        registry->users[i - 1] = registry->users[i];
    }
    registry->nusers -= 1;
    int write_at = 0;
    for (int i = 0; i < registry->nlogs; ++i) {
        if (strcmp(registry->logs[i].uid, uid) != 0) registry->logs[write_at++] = registry->logs[i];
    }
    registry->nlogs = write_at;
    return true;
}

void reg_log(Registry *registry, const Log *entry) {
    User *user = reg_find(registry, entry->uid);
    if (user == NULL || registry->nlogs >= MAX_LOGS) return;
    user->quality = entry->quality;
    user->caffeine = entry->caffeine;
    user->exercise = entry->exercise;
    user->logs += 1;
    user->last_date = entry->date;
    registry->logs[registry->nlogs++] = *entry;
}

void reg_copy(Registry *dst, const Registry *src) {
    *dst = *src;
}
