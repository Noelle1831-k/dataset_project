#include "app.hpp"

namespace ranking {

int compare(const Kingdom &left, const Kingdom &right) {
    ll score_left = left.score();
    ll score_right = right.score();
    if (score_left != score_right) {
        return score_left > score_right ? -1 : 1;
    }
    if (left.army != right.army) {
        return left.army > right.army ? -1 : 1;
    }
    if (left.id < right.id) {
        return -1;
    }
    if (left.id > right.id) {
        return 1;
    }
    return 0;
}

namespace {

bool before(const Kingdom *left, const Kingdom *right) {
    return compare(*left, *right) < 0;
}

}  // namespace

std::string rank(const Store &store, ll limit) {
    if (limit < 1) {
        return "ERR ARG";
    }
    std::vector<const Kingdom *> pool;
    for (const std::string &kid : store.alive_ids()) {
        pool.push_back(store.find(kid));
    }
    std::sort(pool.begin(), pool.end(), before);
    if (pool.empty()) {
        return "RANK 0";
    }
    std::string text;
    ll position = 1;
    for (const Kingdom *kingdom : pool) {
        if (position > limit) {
            break;
        }
        if (position > 1) {
            text += "\n";
        }
        text += "RANK " + std::to_string(position) + " " + kingdom->id + " " +
                std::to_string(kingdom->score()) + " " + std::to_string(kingdom->army);
        position += 1;
    }
    return text;
}

const Kingdom *leader(const Store &store) {
    std::vector<const Kingdom *> pool;
    for (const std::string &kid : store.alive_ids()) {
        pool.push_back(store.find(kid));
    }
    if (pool.empty()) {
        return nullptr;
    }
    const Kingdom *best = pool[0];
    for (const Kingdom *kingdom : pool) {
        if (compare(*kingdom, *best) < 0) {
            best = kingdom;
        }
    }
    return best;
}

}  // namespace ranking
