#include "common.hpp"

namespace engine {

using namespace std;

bool dom_make_room(const string &rid, i64 tier, i64 reward, i64 cost, Room &out) {
    if (tier < TIER_MIN || tier > TIER_MAX) {
        return false;
    }
    if (reward < REWARD_MIN || reward > REWARD_MAX) {
        return false;
    }
    if (cost < COST_MIN || cost > COST_MAX) {
        return false;
    }
    out.id = rid;
    out.tier = tier;
    out.reward = reward;
    out.cost = cost;
    out.state = STATE_LOCKED;
    out.hints = 0;
    out.payout = 0;
    return true;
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

}  // namespace engine
