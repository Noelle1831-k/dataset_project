#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::size_t ranking_print(Store& store, int metric, int top_n) {
    std::vector<PlayerAgg> players = analytics_collect(store_active(store));
    std::vector<PlayerAgg> eligible;
    for (const PlayerAgg& agg : players) {
        if (agg.attempts >= 3) {
            eligible.push_back(agg);
        }
    }
    std::sort(eligible.begin(), eligible.end(), [metric](const PlayerAgg& left, const PlayerAgg& right) {
        if (metric == 0) {
            if (left.acc_bp != right.acc_bp) {
                return left.acc_bp > right.acc_bp;
            }
            if (left.attempts != right.attempts) {
                return left.attempts > right.attempts;
            }
        } else if (metric == 1) {
            if (left.points != right.points) {
                return left.points > right.points;
            }
            if (left.acc_bp != right.acc_bp) {
                return left.acc_bp > right.acc_bp;
            }
            if (left.attempts != right.attempts) {
                return left.attempts > right.attempts;
            }
        } else {
            if (left.attempts != right.attempts) {
                return left.attempts > right.attempts;
            }
            if (left.points != right.points) {
                return left.points > right.points;
            }
        }
        return left.player < right.player;
    });
    int shown = std::min(top_n, static_cast<int>(eligible.size()));
    for (int index = 0; index < shown; index += 1) {
        const PlayerAgg& agg = eligible[static_cast<std::size_t>(index)];
        std::cout << "RANK " << index + 1 << " " << agg.player << " " << agg.acc_bp << " "
                  << agg.points << " " << agg.attempts << "\n";
    }
    std::cout << "RANK_END " << shown << "\n";
    return static_cast<std::size_t>(shown);
}
