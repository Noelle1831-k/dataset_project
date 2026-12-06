#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::vector<PlayerAgg> analytics_collect(const std::vector<Shot>& shots) {
    std::vector<PlayerAgg> players;
    for (const Shot& shot : shots) {
        PlayerAgg* found = nullptr;
        for (PlayerAgg& agg : players) {
            if (agg.player == shot.player) {
                found = &agg;
                break;
            }
        }
        if (found == nullptr) {
            PlayerAgg fresh;
            fresh.player = shot.player;
            fresh.attempts = 0;
            fresh.made = 0;
            fresh.points = 0;
            fresh.acc_bp = 0;
            players.push_back(fresh);
            found = &players.back();
        }
        found->attempts += 1;
        if (shot.made == 1) {
            found->made += 1;
            found->points += points_for_type(shot.type);
        }
    }
    for (PlayerAgg& agg : players) {
        agg.acc_bp = agg.attempts > 0 ? (agg.made * 10000) / agg.attempts : 0;
    }
    return players;
}

ShotStats analytics_stats(const std::vector<Shot>& shots) {
    ShotStats stats;
    stats.attempts = 0;
    stats.made = 0;
    stats.points = 0;
    stats.distance_sum = 0;
    stats.acc_bp = 0;
    stats.avg_dist_x100 = 0;
    stats.streak = 0;
    for (int row = 0; row < 4; row += 1) {
        stats.zones[row][0] = 0;
        stats.zones[row][1] = 0;
    }
    for (const Shot& shot : shots) {
        stats.attempts += 1;
        stats.distance_sum += shot.distance;
        int zone = zone_index(shot.distance);
        stats.zones[zone][0] += 1;
        if (shot.made == 1) {
            stats.made += 1;
            stats.points += points_for_type(shot.type);
            stats.zones[zone][1] += 1;
        }
    }
    std::vector<const Shot*> ordered;
    for (const Shot& shot : shots) {
        ordered.push_back(&shot);
    }
    std::sort(ordered.begin(), ordered.end(), [](const Shot* left, const Shot* right) {
        return left->seq < right->seq;
    });
    int current_streak = 0;
    for (const Shot* shot : ordered) {
        if (shot->made == 1) {
            current_streak += 1;
            if (current_streak > stats.streak) {
                stats.streak = current_streak;
            }
        } else {
            current_streak = 0;
        }
    }
    if (stats.attempts > 0) {
        stats.acc_bp = (stats.made * 10000) / stats.attempts;
        stats.avg_dist_x100 = (stats.distance_sum * 100) / stats.attempts;
    }
    return stats;
}

bool analytics_scope_stats(const Store& store, const std::string& scope, ShotStats& out) {
    std::vector<Shot> shots = store_active(store);
    if (scope != "*") {
        std::vector<Shot> filtered;
        for (const Shot& shot : shots) {
            if (shot.player == scope) {
                filtered.push_back(shot);
            }
        }
        shots = filtered;
        if (shots.empty()) {
            return false;
        }
    }
    out = analytics_stats(shots);
    return true;
}

void analytics_print(const std::string& scope, const ShotStats& stats) {
    std::cout << "STATS " << scope << " attempts=" << stats.attempts << " made=" << stats.made
              << " points=" << stats.points << " acc_bp=" << stats.acc_bp
              << " avg_dist_x100=" << stats.avg_dist_x100 << " streak=" << stats.streak << "\n";
    const char* names[4] = {"PAINT", "MID", "LONG", "DEEP"};
    for (int index = 0; index < 4; index += 1) {
        std::cout << "ZONE " << names[index] << " " << stats.zones[index][0] << " "
                  << stats.zones[index][1] << "\n";
    }
    int best = -1;
    int best_made = -1;
    int best_attempts = -1;
    for (int index = 0; index < 4; index += 1) {
        int made = stats.zones[index][1];
        int attempts = stats.zones[index][0];
        if (made > best_made || (made == best_made && attempts > best_attempts)) {
            best = index;
            best_made = made;
            best_attempts = attempts;
        }
    }
    if (stats.attempts == 0) {
        std::cout << "HOT NONE\n";
    } else {
        std::cout << "HOT " << names[best] << "\n";
    }
}
