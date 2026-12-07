#include "common.hpp"

namespace engine {
using namespace std;

Player *reg_player(Registry &reg, const string &pid) {
    auto found = reg.players.find(pid);
    if (found == reg.players.end()) {
        return nullptr;
    }
    return &found->second;
}

Listing *reg_listing(Registry &reg, const string &lid) {
    auto found = reg.listings.find(lid);
    if (found == reg.listings.end()) {
        return nullptr;
    }
    return &found->second;
}

void reg_add_player(Registry &reg, const Player &player) {
    reg.players[player.id] = player;
}

void reg_add_listing(Registry &reg, const Listing &listing) {
    reg.listings[listing.id] = listing;
    reg.counter.posted += 1;
}

bool reg_drop_listing(Registry &reg, const string &lid) {
    // Deletion is silent; callers own the removed/sold-out counters.
    auto found = reg.listings.find(lid);
    if (found == reg.listings.end()) {
        return false;
    }
    reg.listings.erase(found);
    return true;
}

size_t reg_player_count(const Registry &reg) {
    return reg.players.size();
}

size_t reg_listing_count(const Registry &reg) {
    return reg.listings.size();
}

i64 reg_mean_bps(const Registry &reg, const string &pid) {
    auto found = reg.players.find(pid);
    if (found == reg.players.end()) {
        return 0;
    }
    return met_rating_bps(found->second.rating_sum, found->second.rating_count);
}

}  // namespace engine
