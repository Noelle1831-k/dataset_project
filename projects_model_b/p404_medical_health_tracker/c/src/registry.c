#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_total_records(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->users[index].nrecords;
    }
    return total;
}

bool reg_has(const Registry *registry, const char *id) {
    return reg_find_const(registry, id) != NULL;
}

User *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->users[index].id, id) == 0) {
            return &registry->users[index];
        }
    }
    return NULL;
}

const User *reg_find_const(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->users[index].id, id) == 0) {
            return &registry->users[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const User *user) {
    if (reg_has(registry, user->id)) {
        return ST_EXISTS;
    }
    if (registry->count >= P404_MAX_USERS) {
        return ST_FULL;
    }
    registry->users[registry->count] = *user;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->users[index].id, id) == 0) {
            int remaining = registry->count - index - 1;
            if (remaining > 0) {
                memmove(&registry->users[index], &registry->users[index + 1],
                        (size_t)remaining * sizeof(User));
            }
            registry->count -= 1;
            memset(&registry->users[registry->count], 0, sizeof(User));
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

static int compare_user_id(const void *left, const void *right) {
    const User *a = *(const User *const *)left;
    const User *b = *(const User *const *)right;
    return strcmp(a->id, b->id);
}

int reg_collect_sorted(const Registry *registry, const User **out, int cap) {
    int count = registry->count < cap ? registry->count : cap;
    for (int index = 0; index < count; ++index) {
        out[index] = &registry->users[index];
    }
    qsort((void *)out, (size_t)count, sizeof(const User *), compare_user_id);
    return count;
}
