#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_count(const Registry *reg) {
    return reg->player_count;
}

bool reg_has(const Registry *reg, const char *player_id) {
    return reg_find((Registry *)reg, player_id) != NULL;
}

Player *reg_find(Registry *reg, const char *player_id) {
    for (int index = 0; index < reg->player_count; index++) {
        if (strcmp(reg->players[index].player_id, player_id) == 0) {
            return &reg->players[index];
        }
    }
    return NULL;
}

Player *reg_add(Registry *reg, const char *player_id, const char *game_code,
                int64_t skill_bp, Strategy strategy) {
    if (reg_has(reg, player_id) || reg->player_count >= MAX_PLAYERS) {
        return NULL;
    }
    Player *player = &reg->players[reg->player_count];
    reg->player_count++;
    snprintf(player->player_id, sizeof(player->player_id), "%s", player_id);
    snprintf(player->game_code, sizeof(player->game_code), "%s", game_code);
    player->skill_bp = skill_bp;
    player->strategy = strategy;
    player->matches = 0;
    player->total = 0;
    player->best = 0;
    player->last = 0;
    return player;
}

bool reg_remove(Registry *reg, const char *player_id) {
    if (reg->player_count == 0) {
        return false;
    }
    Player *last = &reg->players[reg->player_count - 1];
    if (strcmp(last->player_id, player_id) != 0) {
        return false;
    }
    reg->player_count--;
    return true;
}

int reg_players_for_game(Registry *reg, const char *game_code,
                         Player **out, int capacity) {
    int count = 0;
    for (int index = 0; index < reg->player_count && count < capacity; index++) {
        if (strcmp(reg->players[index].game_code, game_code) == 0) {
            out[count] = &reg->players[index];
            count++;
        }
    }
    for (int index = 1; index < count; index++) {
        Player *key = out[index];
        int position = index - 1;
        while (position >= 0 &&
               strcmp(out[position]->player_id, key->player_id) > 0) {
            out[position + 1] = out[position];
            position--;
        }
        out[position + 1] = key;
    }
    return count;
}

bool reg_append_score(Registry *reg, const char *game_code, int64_t score) {
    if (reg->score_count >= MAX_SCORES) {
        return false;
    }
    ScoreEntry *entry = &reg->scores[reg->score_count];
    reg->score_count++;
    snprintf(entry->game_code, sizeof(entry->game_code), "%s", game_code);
    entry->value = score;
    return true;
}

bool reg_pop_score(Registry *reg, const char *game_code, int64_t *score) {
    if (reg->score_count == 0) {
        return false;
    }
    ScoreEntry *entry = &reg->scores[reg->score_count - 1];
    if (strcmp(entry->game_code, game_code) != 0) {
        return false;
    }
    *score = entry->value;
    reg->score_count--;
    return true;
}
