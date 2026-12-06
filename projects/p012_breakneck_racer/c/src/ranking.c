#include "app.h"

int rank_less(const RaceCar *a, const RaceCar *b) {
    if (a->progress != b->progress) {
        return a->progress > b->progress;
    }
    if (a->damage != b->damage) {
        return a->damage < b->damage;
    }
    return strcmp(a->cid, b->cid) < 0;
}

int ranked_cars(Race *race, RaceCar *board[MAX_FIELD]) {
    int n = 0;
    int i = 0;
    while (i < race->n) {
        board[n] = &race->cars[i];
        n += 1;
        i += 1;
    }
    int j = 1;
    while (j < n) {
        RaceCar *key = board[j];
        int k = j - 1;
        while (k >= 0 && rank_less(key, board[k])) {
            board[k + 1] = board[k];
            k -= 1;
        }
        board[k + 1] = key;
        j += 1;
    }
    return n;
}

int top_k(Race *race, int k, RaceCar *board[MAX_FIELD]) {
    int n = ranked_cars(race, board);
    int limit = k;
    if (limit > n) {
        limit = n;
    }
    if (limit < 1) {
        limit = 1;
    }
    return limit;
}

RaceCar *leader_first(Race *race) {
    RaceCar *board[MAX_FIELD];
    int n = ranked_cars(race, board);
    if (n == 0) {
        return NULL;
    }
    return board[0];
}
