#include "app.hpp"

#include <algorithm>

namespace ranking {

std::vector<Player> sortPlayers(std::vector<Player> players) {
    std::sort(players.begin(), players.end(), [](const Player &left, const Player &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.pid < right.pid;
    });
    return players;
}

bool comparePlans(const MovePlan &left, const MovePlan &right, int target) {
    int leftFinish = left.score >= target ? 1 : 0;
    int rightFinish = right.score >= target ? 1 : 0;
    if (leftFinish != rightFinish) {
        return leftFinish > rightFinish;
    }
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.energy != right.energy) {
        return left.energy > right.energy;
    }
    if (left.steps != right.steps) {
        return left.steps < right.steps;
    }
    return left.invest < right.invest;
}

bool chooseStrategy(const GameState &state, int pid, StrategyTip &tip) {
    const Player *player = state.find(pid);
    if (player == nullptr) {
        return false;
    }
    MovePlan best;
    bool found = false;
    for (int steps = 1; steps <= 6; steps += 1) {
        int room = player->energy - steps;
        if (room < 0) {
            continue;
        }
        int limit = std::min(10, room);
        for (int invest = 0; invest <= limit; invest += 1) {
            MovePlan plan;
            if (!mutations::simulateMove(*player, steps, invest, plan)) {
                continue;
            }
            if (!found || comparePlans(plan, best, state.target)) {
                best = plan;
                found = true;
            }
        }
    }
    if (!found) {
        tip.steps = 0;
        tip.invest = 0;
        tip.score = player->score;
        tip.energy = player->energy;
        tip.code = "WAIT";
        return true;
    }
    tip.steps = best.steps;
    tip.invest = best.invest;
    tip.score = best.score;
    tip.energy = best.energy;
    if (best.score >= state.target) {
        tip.code = "FINISH";
    } else if (best.lap == 1) {
        tip.code = "LAP";
    } else if (best.energy <= 3) {
        tip.code = "RISK";
    } else if (best.gain >= 8) {
        tip.code = "BONUS";
    } else {
        tip.code = "BUILD";
    }
    return true;
}

}  // namespace ranking
