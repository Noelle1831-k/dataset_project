#include "app.h"

void sort_players(Player *players, int count) {
    int i;
    for (i = 1; i < count; i += 1) {
        Player current = players[i];
        int j = i - 1;
        while (j >= 0) {
            bool before = players[j].score > current.score;
            bool tie = players[j].score == current.score &&
                       players[j].pid < current.pid;
            if (before || tie) {
                break;
            }
            players[j + 1] = players[j];
            j -= 1;
        }
        players[j + 1] = current;
    }
}

bool compare_plans(const MovePlan *left, const MovePlan *right, int target) {
    int left_finish = left->score >= target ? 1 : 0;
    int right_finish = right->score >= target ? 1 : 0;
    if (left_finish != right_finish) {
        return left_finish > right_finish;
    }
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->energy != right->energy) {
        return left->energy > right->energy;
    }
    if (left->steps != right->steps) {
        return left->steps < right->steps;
    }
    return left->invest < right->invest;
}

bool choose_strategy(const GameState *state, int pid, StrategyTip *tip) {
    const Player *player = state_find((GameState *)state, pid);
    MovePlan best;
    bool found = false;
    int steps;
    if (player == NULL) {
        return false;
    }
    for (steps = 1; steps <= 6; steps += 1) {
        int room = player->energy - steps;
        int limit;
        int invest;
        if (room < 0) {
            continue;
        }
        limit = room < 10 ? room : 10;
        for (invest = 0; invest <= limit; invest += 1) {
            MovePlan plan;
            if (!simulate_move(player, steps, invest, &plan)) {
                continue;
            }
            if (!found || compare_plans(&plan, &best, state->target)) {
                best = plan;
                found = true;
            }
        }
    }
    if (!found) {
        tip->steps = 0;
        tip->invest = 0;
        tip->score = player->score;
        tip->energy = player->energy;
        strcpy(tip->code, "WAIT");
        return true;
    }
    tip->steps = best.steps;
    tip->invest = best.invest;
    tip->score = best.score;
    tip->energy = best.energy;
    if (best.score >= state->target) {
        strcpy(tip->code, "FINISH");
    } else if (best.lap == 1) {
        strcpy(tip->code, "LAP");
    } else if (best.energy <= 3) {
        strcpy(tip->code, "RISK");
    } else if (best.gain >= 8) {
        strcpy(tip->code, "BONUS");
    } else {
        strcpy(tip->code, "BUILD");
    }
    return true;
}
