#include "app.h"

int weighted_value(const Player *player) {
    return (player->skill * 3 + player->form * 2 + player->exp * 1) / 10;
}

int bias_of(const Player *player) {
    if (player->games <= 0) {
        return 0;
    }
    int raw = trunc_div(player->residual, player->games);
    return clamp_int(raw, -100, 100);
}

int predict_score(const Player *player, const char *gtype, int count) {
    int score = game_base(gtype) + weighted_value(player);
    score += strategy_bonus(player->strategy);
    score += bias_of(player);
    if (count > 2) {
        score -= 20 * (count - 2);
    }
    return clamp_int(score, 0, 1000);
}

static int compare_scored(const void *left, const void *right) {
    const Scored *first = (const Scored *)left;
    const Scored *second = (const Scored *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    if (first->player.pid < second->player.pid) {
        return -1;
    } else if (first->player.pid > second->player.pid) {
        return 1;
    }
    return 0;
}

int rank_players(const Player *players, int count_players, const char *gtype,
                 int count, Scored *out) {
    for (int index = 0; index < count_players; ++index) {
        out[index].player = players[index];
        out[index].score = predict_score(&players[index], gtype, count);
    }
    qsort(out, (size_t)count_players, sizeof(Scored), compare_scored);
    return count_players;
}

void print_ranking(const Scored *scored, int count, const char *gtype) {
    int rank = 1;
    for (int index = 0; index < count; ++index) {
        printf("RANK %d %d %s %d\n", rank, scored[index].player.pid,
               scored[index].player.name, scored[index].score);
        rank += 1;
    }
    printf("PREDICT count=%d type=%s\n", count, gtype);
}

int best_player(const Store *store, const char *gtype) {
    if (store->count == 0) {
        return 0;
    }
    Scored *scored = (Scored *)malloc(sizeof(Scored) * (size_t)store->count);
    if (scored == NULL) {
        return 0;
    }
    rank_players(store->players, store->count, gtype, store->count, scored);
    int pid = scored[0].player.pid;
    free(scored);
    return pid;
}
