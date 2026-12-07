#include "app.hpp"

MutationResult::MutationResult() {
    ok = false;
    pid = 0;
}

namespace mutations {

void initGame(GameState &state, int player_count, int target) {
    state.reset(player_count, target);
}

bool simulateMove(const Player &player, int steps, int invest, MovePlan &plan) {
    int cost = steps + invest;
    if (player.energy < cost) {
        return false;
    }
    int raw_position = player.pos + steps;
    int lap = raw_position >= store::BOARD_SIZE ? 1 : 0;
    int destination = raw_position % store::BOARD_SIZE;
    int gain = store::boardScore(destination) + 2 * invest;
    if (lap == 1) {
        gain += 10;
    }
    int energy = player.energy - cost + store::boardEnergy(destination);
    if (lap == 1) {
        energy += 5;
    }
    if (energy < 0) {
        energy = 0;
    }
    plan.from = player.pos;
    plan.to = destination;
    plan.gain = gain;
    plan.lap = lap;
    plan.energy = energy;
    plan.score = player.score + gain;
    plan.steps = steps;
    plan.invest = invest;
    return true;
}

MutationResult applyMove(GameState &state, int pid, int steps, int invest) {
    MutationResult result;
    Player *player = state.find(pid);
    if (player == nullptr) {
        result.error = "ERR NO_PLAYER";
        return result;
    }
    MovePlan plan;
    if (!simulateMove(*player, steps, invest, plan)) {
        result.error = "ERR RESOURCE";
        return result;
    }
    player->pos = plan.to;
    player->energy = plan.energy;
    player->score = plan.score;
    player->laps += plan.lap;
    player->moves += 1;
    result.ok = true;
    result.pid = pid;
    result.plan = plan;
    return result;
}

MutationResult dropPlayer(GameState &state, int pid) {
    MutationResult result;
    if (state.find(pid) == nullptr) {
        result.error = "ERR NO_PLAYER";
        return result;
    }
    state.remove(pid);
    result.ok = true;
    result.pid = pid;
    return result;
}

}  // namespace mutations
