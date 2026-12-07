#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_add(Registry *reg, const User *user, const char **err) {
    if (reg_find(reg, user->id) >= 0) {
        *err = "EXISTS";
        return ST_BAD_ARG;
    }
    if (reg->count >= MAX_USERS) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    reg->users[reg->count] = *user;
    reg->count++;
    return ST_OK;
}

int reg_find(const Registry *reg, const char *uid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->users[i].id, uid) == 0) {
            return i;
        }
    }
    return -1;
}

User *reg_get(Registry *reg, const char *uid) {
    int index = reg_find(reg, uid);
    return index < 0 ? NULL : &reg->users[index];
}

int64_t reg_total_spent(const User *user) {
    int64_t total = 0;
    for (int i = 0; i < user->nb; i++) {
        total += user->bspent[i];
    }
    return total;
}

int64_t reg_total_limit(const User *user) {
    int64_t total = 0;
    for (int i = 0; i < user->nb; i++) {
        total += user->blimit[i];
    }
    return total;
}
