#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_plan = 1;
}

User *reg_get(Registry *registry, const char *id) {
    for (int i = 0; i < registry->n_users; ++i) {
        if (registry->users[i].used && strcmp(registry->users[i].id, id) == 0) {
            return &registry->users[i];
        }
    }
    return NULL;
}

bool reg_has(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->n_users; ++i) {
        if (registry->users[i].used && strcmp(registry->users[i].id, id) == 0) return true;
    }
    return false;
}

bool reg_add(Registry *registry, const User *user) {
    if (registry->n_users >= MAX_USERS) return false;
    registry->users[registry->n_users] = *user;
    registry->users[registry->n_users].used = true;
    registry->n_users++;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->n_users; ++i) {
        if (strcmp(registry->users[i].id, id) == 0) {
            for (int j = i + 1; j < registry->n_users; ++j) {
                registry->users[j - 1] = registry->users[j];
            }
            registry->n_users--;
            memset(&registry->users[registry->n_users], 0, sizeof(User));
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->n_users;
}

void reg_snapshot(const Registry *registry, Registry *copy) {
    memcpy(copy, registry, sizeof(Registry));
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    memcpy(registry, snapshot, sizeof(Registry));
}
