#include "common.h"

void dom_defaults(DomConfig *config)
{
    config->seed = 1;
    config->players = 2;
    config->dice = 2;
    config->sides = 6;
}

bool dom_assign(DomConfig *config, const char *key, int64_t value)
{
    if (strcmp(key, "seed") == 0) {
        config->seed = value;
    } else if (strcmp(key, "players") == 0) {
        config->players = value;
    } else if (strcmp(key, "dice") == 0) {
        config->dice = value;
    } else if (strcmp(key, "sides") == 0) {
        config->sides = value;
    } else {
        return false;
    }
    return true;
}

bool dom_validate(const DomConfig *config)
{
    if (config->seed < 0 || config->seed > 2147483647LL) {
        return false;
    }
    if (config->players < 1 || config->players > 8) {
        return false;
    }
    if (config->dice < 1 || config->dice > 6) {
        return false;
    }
    return config->sides >= 2 && config->sides <= 20;
}

int64_t dom_advance_seed(int64_t seed)
{
    return (seed * 1103515245LL + 12345LL) & 0x7fffffffLL;
}

void dom_roll_values(int64_t seed, int count, int sides, int values[DICE_MAX],
                     int *value_count, int64_t *after)
{
    int64_t current = seed;
    *value_count = 0;
    for (int i = 0; i < count; i++) {
        current = dom_advance_seed(current);
        values[i] = (int)(current % sides) + 1;
        *value_count += 1;
    }
    *after = current;
}

void dom_build_roll(DomRoll *roll, int64_t seq, int player, int players,
                    const int values[DICE_MAX], int value_count, int64_t after)
{
    memset(roll, 0, sizeof(*roll));
    roll->seq = seq;
    roll->player = player;
    roll->round = (seq - 1) / players + 1;
    roll->dice_count = value_count;
    roll->seed_after = after;
    for (int i = 0; i < value_count; i++) {
        roll->dice[i] = values[i];
        roll->total += values[i];
    }
}

int dom_player_id(int64_t turn, int players)
{
    return (int)((turn - 1) % players) + 1;
}
