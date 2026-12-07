#include "common.h"

void reg_reset(Registry *reg, const Config *config) {
    memset(reg, 0, sizeof(*reg));
    reg->config = *config;
    reg->ready = true;
    reg->next_player = 1;
}

int64_t reg_player_id(Registry *reg, const char *name) {
    for (int at = 0; at < reg->player_count; at++) {
        if (strcmp(reg->players[at].name, name) == 0) {
            return reg->players[at].id;
        }
    }
    PlayerRef *player = &reg->players[reg->player_count];
    snprintf(player->name, sizeof(player->name), "%s", name);
    player->id = reg->next_player;
    reg->player_count += 1;
    reg->next_player += 1;
    return player->id;
}

bool reg_add(Registry *reg, const Roll *roll) {
    if (reg->roll_count >= MAX_ROLLS) {
        return false;
    }
    reg->rolls[reg->roll_count] = *roll;
    reg->roll_count += 1;
    reg->total_sum += roll->total;
    return true;
}

const Roll *reg_get(const Registry *reg, int64_t roll_id) {
    for (int at = 0; at < reg->roll_count; at++) {
        if (reg->rolls[at].roll_id == roll_id) {
            return &reg->rolls[at];
        }
    }
    return NULL;
}

int reg_active_count(const Registry *reg) {
    return reg->roll_count;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    reg->roll_count = snapshot->roll_count;
    reg->player_count = snapshot->player_count;
    reg->next_player = snapshot->next_player;
    memcpy(reg->players, snapshot->players,
           (size_t)snapshot->player_count * sizeof(PlayerRef));
    reg->total_sum = 0;
    for (int at = 0; at < reg->roll_count; at++) {
        reg->total_sum += reg->rolls[at].total;
    }
}
