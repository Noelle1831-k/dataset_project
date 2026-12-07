#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

User *reg_find(Registry *registry, const char *uid) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->users[index].uid, uid) == 0) {
            return &registry->users[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const User *user) {
    if (reg_find(registry, user->uid) != NULL) {
        return ST_EXISTS;
    }
    if (registry->count >= MAX_USERS) {
        return ST_EMPTY;
    }
    registry->users[registry->count] = *user;
    registry->count++;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const User *user) {
    User *existing = reg_find(registry, user->uid);
    if (existing != NULL) {
        *existing = *user;
        return ST_OK;
    }
    return reg_add(registry, user);
}

bool reg_remove(Registry *registry, const char *uid) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->users[index].uid, uid) != 0) {
            continue;
        }
        int moved = registry->count - index - 1;
        if (moved > 0) {
            memmove(&registry->users[index], &registry->users[index + 1],
                    (size_t)moved * sizeof(User));
        }
        registry->count--;
        return true;
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_catalog_count(void) {
    int count = 0;
    (void)dom_catalog(&count);
    return count;
}
