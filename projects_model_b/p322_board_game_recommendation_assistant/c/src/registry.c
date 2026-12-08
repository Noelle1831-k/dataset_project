#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

bool reg_contains(const Registry *reg, const char *id) {
    return reg_find(reg, id) != NULL;
}

const Game *reg_find(const Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->games[index].id, id) == 0) return &reg->games[index];
    }
    return NULL;
}

bool reg_add(Registry *reg, const Game *game, Error *err) {
    if (reg_contains(reg, game->id)) {
        err_set(err, "EXISTS", game->id);
        return false;
    }
    if (reg->count >= REG_MAX_GAMES) {
        err_set(err, "BAD_ARG", "capacity");
        return false;
    }
    reg->games[reg->count++] = *game;
    return true;
}

bool reg_replace(Registry *reg, const Game *game, Error *err) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->games[index].id, game->id) == 0) {
            reg->games[index] = *game;
            return true;
        }
    }
    err_set(err, "NOT_FOUND", game->id);
    return false;
}

bool reg_remove(Registry *reg, const char *id, Game *out, Error *err) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->games[index].id, id) == 0) {
            *out = reg->games[index];
            for (size_t shift = index + 1; shift < reg->count; ++shift)
                reg->games[shift - 1] = reg->games[shift];
            --reg->count;
            return true;
        }
    }
    err_set(err, "NOT_FOUND", id);
    return false;
}

size_t reg_export(const Registry *reg, Game *out) {
    for (size_t index = 0; index < reg->count; ++index) out[index] = reg->games[index];
    return reg->count;
}

void reg_restore(Registry *reg, const Game *games, size_t count) {
    for (size_t index = 0; index < count; ++index) reg->games[index] = games[index];
    reg->count = count;
}
