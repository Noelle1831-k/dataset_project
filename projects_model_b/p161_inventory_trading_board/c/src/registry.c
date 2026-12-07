#include "common.h"

Player *reg_find_player(Registry *reg, const char *pid) {
    if (reg == NULL || pid == NULL) {
        return NULL;
    }
    for (int i = 0; i < reg->player_count; i++) {
        if (strcmp(reg->players[i].id, pid) == 0) {
            return &reg->players[i];
        }
    }
    return NULL;
}

Listing *reg_find_listing(Registry *reg, const char *lid) {
    if (reg == NULL || lid == NULL) {
        return NULL;
    }
    for (int i = 0; i < reg->listing_count; i++) {
        if (strcmp(reg->listings[i].id, lid) == 0) {
            return &reg->listings[i];
        }
    }
    return NULL;
}

bool reg_add_player(Registry *reg, const Player *player) {
    if (reg == NULL || player == NULL || reg->player_count >= P161_MAX_PLAYERS) {
        return false;
    }
    reg->players[reg->player_count] = *player;
    reg->player_count += 1;
    return true;
}

bool reg_add_listing(Registry *reg, const Listing *listing) {
    if (reg == NULL || listing == NULL ||
        reg->listing_count >= P161_MAX_LISTINGS) {
        return false;
    }
    reg->listings[reg->listing_count] = *listing;
    reg->listing_count += 1;
    reg->counter.posted += 1;
    return true;
}

bool reg_drop_listing(Registry *reg, const char *lid) {
    // Deletion is silent; callers own the removed/sold-out counters.
    if (reg == NULL || lid == NULL) {
        return false;
    }
    for (int i = 0; i < reg->listing_count; i++) {
        if (strcmp(reg->listings[i].id, lid) == 0) {
            for (int j = i; j + 1 < reg->listing_count; j++) {
                reg->listings[j] = reg->listings[j + 1];
            }
            reg->listing_count -= 1;
            return true;
        }
    }
    return false;
}

int64_t reg_mean_bps(const Registry *reg, const char *pid) {
    if (reg == NULL || pid == NULL) {
        return 0;
    }
    for (int i = 0; i < reg->player_count; i++) {
        if (strcmp(reg->players[i].id, pid) == 0) {
            return met_rating_bps(reg->players[i].rating_sum,
                                  reg->players[i].rating_count);
        }
    }
    return 0;
}
