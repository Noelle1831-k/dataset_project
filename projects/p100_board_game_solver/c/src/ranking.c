#include "app.h"

static const int PLAN_STEPS[6] = {-3, -2, -1, 1, 2, 3};

int candidate_score(const GameState *state, const Player *player, int step, bool *feasible) {
    int magnitude = step < 0 ? -step : step;
    int cost = magnitude * 2;
    if (cost > player->res) {
        *feasible = false;
        return 0;
    }
    int raw = player->pos + step;
    int target = clamp_int(raw, 0, state->n - 1);
    int score = cell_at(state, target) * 10 - cost * 3;
    if (target == state->n - 1) {
        score += 6;
    }
    if (target != raw) {
        score -= 4;
    }
    *feasible = true;
    return score;
}

static bool better_step(int step, int score, int best_step, int best_score, bool has_best) {
    if (!has_best) {
        return true;
    }
    if (score != best_score) {
        return score > best_score;
    }
    int magnitude = step < 0 ? -step : step;
    int best_magnitude = best_step < 0 ? -best_step : best_step;
    if (magnitude != best_magnitude) {
        return magnitude < best_magnitude;
    }
    return step < best_step;
}

static void best_move(const GameState *state, const Player *player, int *best_step, int *best_score) {
    *best_step = 0;
    *best_score = 0;
    bool has_best = false;
    for (int index = 0; index < 6; ++index) {
        bool feasible = false;
        int score = candidate_score(state, player, PLAN_STEPS[index], &feasible);
        if (!feasible) {
            continue;
        }
        if (better_step(PLAN_STEPS[index], score, *best_step, *best_score, has_best)) {
            *best_step = PLAN_STEPS[index];
            *best_score = score;
            has_best = true;
        }
    }
}

void cmd_eval(GameState *state, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    if (state->player_count == 0) {
        printf("EVAL NONE\n");
        return;
    }
    for (int index = 0; index < state->player_count; ++index) {
        Player *player = &state->players[index];
        int step = 0;
        int score = 0;
        best_move(state, player, &step, &score);
        if (step == 0) {
            printf("BEST %s NONE 0\n", player->id);
        } else {
            printf("BEST %s %d %d\n", player->id, step, score);
        }
    }
}

static int rank_cmp(const void *left, const void *right) {
    const Player *a = (const Player *)left;
    const Player *b = (const Player *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->res != b->res) {
        return a->res > b->res ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_rank(GameState *state, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    if (state->player_count == 0) {
        printf("RANK NONE\n");
        return;
    }
    Player *rows = (Player *)malloc(sizeof(Player) * (size_t)state->player_count);
    if (rows == NULL) {
        printf("ERR RANGE\n");
        return;
    }
    int total = active_players(state, rows, state->player_count);
    qsort(rows, (size_t)total, sizeof(Player), rank_cmp);
    for (int index = 0; index < total; ++index) {
        printf("RANK %s %d %d\n", rows[index].id, rows[index].score, rows[index].res);
    }
    free(rows);
}
