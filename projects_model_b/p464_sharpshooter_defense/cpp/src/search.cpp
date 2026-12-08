#include "common.hpp"

using namespace std;
using namespace engine;

static bool sniperPrimary(const Sniper* left, const Sniper* right,
                          const string& sortKey) {
    if (sortKey == "score") {
        return left->score < right->score;
    }
    if (sortKey == "kills") {
        return left->kills < right->kills;
    }
    return left->ammo < right->ammo;
}

static bool enemyPrimary(const Enemy* left, const Enemy* right,
                         const string& sortKey) {
    if (sortKey == "hp") {
        return left->hp < right->hp;
    }
    if (sortKey == "progress") {
        return left->progress < right->progress;
    }
    return left->lane < right->lane;
}

vector<const Sniper*> engine::filterSnipers(const Registry& registry, int lane,
                                            i64 minimum,
                                            const string& sortKey,
                                            int limit) {
    vector<const Sniper*> rows;
    for (const auto& entry : registry.snipers) {
        const Sniper& sniper = entry.second;
        if (lane != 0 && sniper.lane != lane) {
            continue;
        }
        if (sniper.score < minimum) {
            continue;
        }
        rows.push_back(&sniper);
    }
    sort(rows.begin(), rows.end(), [&](const Sniper* left, const Sniper* right) {
        if (sortKey == "id") {
            return left->ident < right->ident;
        }
        if (sniperPrimary(left, right, sortKey)) {
            return false;
        }
        if (sniperPrimary(right, left, sortKey)) {
            return true;
        }
        return left->ident < right->ident;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<const Enemy*> engine::filterEnemies(const Registry& registry, int lane,
                                           i64 minimum,
                                           const string& sortKey,
                                           int limit) {
    vector<const Enemy*> rows;
    for (const auto& entry : registry.enemies) {
        const Enemy& enemy = entry.second;
        if (!enemy.active) {
            continue;
        }
        if (lane != 0 && enemy.lane != lane) {
            continue;
        }
        if (enemy.hp < minimum) {
            continue;
        }
        rows.push_back(&enemy);
    }
    sort(rows.begin(), rows.end(), [&](const Enemy* left, const Enemy* right) {
        if (sortKey == "id") {
            return left->ident < right->ident;
        }
        if (enemyPrimary(left, right, sortKey)) {
            return false;
        }
        if (enemyPrimary(right, left, sortKey)) {
            return true;
        }
        return left->ident < right->ident;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<const Sniper*> engine::rankSnipers(const Registry& registry, int limit) {
    vector<const Sniper*> rows;
    for (const auto& entry : registry.snipers) {
        rows.push_back(&entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Sniper* left, const Sniper* right) {
        if (left->score != right->score) {
            return left->score > right->score;
        }
        if (left->kills != right->kills) {
            return left->kills > right->kills;
        }
        return left->ident < right->ident;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
