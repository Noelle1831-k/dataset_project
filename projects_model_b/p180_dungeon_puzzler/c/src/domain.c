#include "common.h"

const char *dom_state_name(int state) {
    if (state == ROOM_OPEN) {
        return "OPEN";
    }
    if (state == ROOM_SOLVED) {
        return "SOLVED";
    }
    return "LOCKED";
}

int dom_make_room(const char *rid, i64 tier, i64 reward, i64 cost, Room *out) {
    if (tier < TIER_MIN || tier > TIER_MAX) {
        return 0;
    }
    if (reward < REWARD_MIN || reward > REWARD_MAX) {
        return 0;
    }
    if (cost < COST_MIN || cost > COST_MAX) {
        return 0;
    }
    memset(out, 0, sizeof(Room));
    snprintf(out->id, sizeof(out->id), "%s", rid);
    out->tier = tier;
    out->reward = reward;
    out->cost = cost;
    out->hints = 0;
    out->payout = 0;
    out->state = ROOM_LOCKED;
    return 1;
}

i64 dom_payout(i64 reward, i64 hints) {
    return (reward * 100) / (100 + PENALTY_STEP * hints);
}

i64 dom_clamp(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
