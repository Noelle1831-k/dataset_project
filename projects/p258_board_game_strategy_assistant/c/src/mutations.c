#include "app.h"

bool simulate_move(const Player *player, int steps, int invest, MovePlan *plan) {
    int cost = steps + invest;
    int raw_position;
    int lap;
    int destination;
    int gain;
    int energy;
    if (player->energy < cost) {
        return false;
    }
    raw_position = player->pos + steps;
    lap = raw_position >= BOARD_SIZE ? 1 : 0;
    destination = raw_position % BOARD_SIZE;
    gain = board_score(destination) + 2 * invest;
    if (lap == 1) {
        gain += 10;
    }
    energy = player->energy - cost + board_energy(destination);
    if (lap == 1) {
        energy += 5;
    }
    if (energy < 0) {
        energy = 0;
    }
    plan->from = player->pos;
    plan->to = destination;
    plan->gain = gain;
    plan->lap = lap;
    plan->energy = energy;
    plan->score = player->score + gain;
    plan->steps = steps;
    plan->invest = invest;
    return true;
}

MutationResult apply_move(GameState *state, int pid, int steps, int invest) {
    MutationResult result;
    Player *player;
    MovePlan plan;
    result.ok = false;
    result.error = NULL;
    result.pid = pid;
    player = state_find(state, pid);
    if (player == NULL) {
        result.error = "ERR NO_PLAYER";
        return result;
    }
    if (!simulate_move(player, steps, invest, &plan)) {
        result.error = "ERR RESOURCE";
        return result;
    }
    player->pos = plan.to;
    player->energy = plan.energy;
    player->score = plan.score;
    player->laps += plan.lap;
    player->moves += 1;
    result.ok = true;
    result.plan = plan;
    return result;
}

MutationResult drop_player(GameState *state, int pid) {
    MutationResult result;
    result.ok = false;
    result.error = NULL;
    result.pid = pid;
    if (state_find(state, pid) == NULL) {
        result.error = "ERR NO_PLAYER";
        return result;
    }
    state_remove(state, pid);
    result.ok = true;
    return result;
}
