#include "common.h"

#define REG_INITIAL_CAP 64

bool reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->cap = REG_INITIAL_CAP;
    reg->slots = (Player *)malloc(reg->cap * sizeof(Player));
    return reg->slots != NULL;
}

void reg_free(Registry *reg) {
    free(reg->slots);
    reg->slots = NULL;
    reg->used = 0;
    reg->cap = 0;
}

static bool reg_grow(Registry *reg) {
    size_t next = reg->cap * 2;
    Player *slots = (Player *)realloc(reg->slots, next * sizeof(Player));
    if (slots == NULL) {
        return false;
    }
    reg->slots = slots;
    reg->cap = next;
    return true;
}

bool reg_add(Registry *reg, const Player *player) {
    if (reg_find(reg, player->pid) != NULL) {
        return false;
    }
    if (reg->used == reg->cap && !reg_grow(reg)) {
        return false;
    }
    reg->slots[reg->used] = *player;
    reg->slots[reg->used].alive = true;
    reg->used++;
    reg->live++;
    reg->registered++;
    return true;
}

Player *reg_find(Registry *reg, int64_t pid) {
    for (size_t index = 0; index < reg->used; index++) {
        Player *slot = &reg->slots[index];
        if (slot->alive && slot->pid == pid) {
            return slot;
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, int64_t pid, Player *out) {
    Player *slot = reg_find(reg, pid);
    if (slot == NULL) {
        return false;
    }
    if (out != NULL) {
        *out = *slot;
    }
    slot->alive = false;
    reg->live--;
    reg->removed++;
    return true;
}

bool reg_restore(Registry *reg, const JournalEntry *entry) {
    Player player = dom_make_player(entry->pid, entry->name, entry->game);
    player.score = entry->score;
    player.plays = entry->plays;
    if (reg->used == reg->cap && !reg_grow(reg)) {
        return false;
    }
    reg->slots[reg->used] = player;
    reg->used++;
    reg->live++;
    reg->rollbacks++;
    return dom_valid(&player);
}

size_t reg_collect(Registry *reg, const char *game, Player *buf, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < reg->used && count < cap; index++) {
        Player *slot = &reg->slots[index];
        if (!slot->alive || strcmp(slot->game, game) != 0) {
            continue;
        }
        buf[count] = *slot;
        count++;
    }
    return count;
}

int64_t reg_total(const Registry *reg) {
    return reg->live;
}

bool reg_has_game(const Registry *reg, const char *game) {
    for (size_t index = 0; index < reg->used; index++) {
        const Player *slot = &reg->slots[index];
        if (slot->alive && strcmp(slot->game, game) == 0) {
            return true;
        }
    }
    return false;
}
