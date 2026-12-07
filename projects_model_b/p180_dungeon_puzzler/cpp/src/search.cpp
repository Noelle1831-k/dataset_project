#include "common.hpp"

namespace engine {

using namespace std;

namespace {

bool cmp_id(const Room &left, const Room &right) {
    return left.id < right.id;
}

bool cmp_reward(const Room &left, const Room &right) {
    if (left.reward != right.reward) {
        return left.reward > right.reward;
    }
    return left.id < right.id;
}

bool cmp_tier(const Room &left, const Room &right) {
    if (left.tier != right.tier) {
        return left.tier > right.tier;
    }
    if (left.reward != right.reward) {
        return left.reward > right.reward;
    }
    return left.id < right.id;
}

}  // namespace

bool srch_matches(const Room &room, const Args &args) {
    if (args.has("state") && room.state != args.get("state")) {
        return false;
    }
    if (args.has("tier") && room.tier != args.number("tier", 0)) {
        return false;
    }
    if (args.has("minreward") && room.reward < args.number("minreward", 0)) {
        return false;
    }
    if (args.has("id") && room.id != args.get("id")) {
        return false;
    }
    return true;
}

vector<Room> srch_select(const Repository &repo, const Args &args) {
    vector<Room> picked;
    for (const auto &entry : repo.rooms) {
        if (srch_matches(entry.second, args)) {
            picked.push_back(entry.second);
        }
    }
    const string mode = args.has("sort") ? args.get("sort") : string("id");
    if (mode == "reward") {
        sort(picked.begin(), picked.end(), cmp_reward);
    } else if (mode == "tier") {
        sort(picked.begin(), picked.end(), cmp_tier);
    } else {
        sort(picked.begin(), picked.end(), cmp_id);
    }
    if (args.has("k")) {
        const i64 limit = args.number("k", 0);
        if (static_cast<i64>(picked.size()) > limit) {
            picked.resize(static_cast<size_t>(limit));
        }
    }
    return picked;
}

}  // namespace engine
