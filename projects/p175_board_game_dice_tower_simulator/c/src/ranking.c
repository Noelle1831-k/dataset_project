#include "app.h"

bool better(const Player *a, const Player *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->rolls != b->rolls) {
        return a->rolls < b->rolls;
    }
    return a->pid < b->pid;
}

static int cmp_players(const void *left, const void *right) {
    const Player *a = (const Player *)left;
    const Player *b = (const Player *)right;
    if (better(a, b)) {
        return -1;
    }
    if (better(b, a)) {
        return 1;
    }
    return 0;
}

int rank_players(const Player *players, int count, Player *out) {
    int i = 0;
    while (i < count) {
        out[i] = players[i];
        i += 1;
    }
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(Player), cmp_players);
    }
    return count;
}

int top_k(const Player *players, int count, int k, Player *out) {
    Player sorted[MAX_PLAYERS];
    int total = 0;
    int i = 0;
    if (k <= 0) {
        return 0;
    }
    total = rank_players(players, count, sorted);
    if (k > total) {
        k = total;
    }
    while (i < k) {
        out[i] = sorted[i];
        i += 1;
    }
    return k;
}

void cmd_rank(const Game *game, char **args, int argc, char *out) {
    Player shown[MAX_PLAYERS];
    int count = 0;
    int pos = 0;
    size_t used = 0;
    long long k = 0;
    if (argc == 1) {
        if (!app_require_range(args[0], 1, 1000, &k)) {
            snprintf(out, OUT_CAP, "%s", ERR_NUM);
            return;
        }
        count = top_k(game->players, game->player_count, (int)k, shown);
    } else if (argc > 1) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    } else {
        count = rank_players(game->players, game->player_count, shown);
    }
    if (count == 0) {
        snprintf(out, OUT_CAP, "OK RANK 0");
        return;
    }
    used = 0;
    while (pos < count) {
        int added = snprintf(out + used, OUT_CAP - used, "RANK %d %d %s %lld\n",
                             pos + 1, shown[pos].pid, shown[pos].name, shown[pos].score);
        if (added <= 0) {
            break;
        }
        used += (size_t)added;
        pos += 1;
    }
    snprintf(out + used, OUT_CAP - used, "OK RANK %d", count);
}
