#include "common.h"

Config dom_make_config(const char *tower, int dice, int sides, int seed) {
    Config config;
    memset(&config, 0, sizeof(config));
    snprintf(config.tower, sizeof(config.tower), "%s", tower);
    config.dice = dice;
    config.sides = sides;
    config.seed = seed;
    return config;
}

static int derive_die(const Config *config, int64_t sequence,
                      int64_t player_id, int die_index) {
    int64_t raw = (int64_t)config->seed * 131 + sequence * 97 + player_id * 53;
    raw += (int64_t)die_index * 29 + (int64_t)strlen(config->tower) * 17;
    raw += (int64_t)config->sides * 7;
    return (int)(raw % config->sides) + 1;
}

Roll dom_build_roll(const Config *config, int64_t roll_id, const char *player,
                    int64_t player_id, int64_t sequence) {
    Roll roll;
    memset(&roll, 0, sizeof(roll));
    roll.roll_id = roll_id;
    snprintf(roll.player, sizeof(roll.player), "%s", player);
    roll.player_id = player_id;
    roll.perfect = true;
    int index = 0;
    while (index < config->dice) {
        roll.values[index] = derive_die(config, sequence, player_id, index);
        roll.total += roll.values[index];
        if (roll.values[index] > roll.best) {
            roll.best = roll.values[index];
        }
        if (roll.values[index] != config->sides) {
            roll.perfect = false;
        }
        index += 1;
    }
    roll.count = config->dice;
    return roll;
}

void dom_csv(const Roll *roll, char *out, size_t cap) {
    size_t used = 0;
    out[0] = '\0';
    for (int at = 0; at < roll->count && used + 4 < cap; at++) {
        if (at > 0) {
            out[used++] = ',';
        }
        int written = snprintf(out + used, cap - used, "%d", roll->values[at]);
        if (written > 0) {
            used += (size_t)written;
        }
    }
}

bool dom_valid_face(int face, int sides) {
    return face >= 1 && face <= sides;
}
