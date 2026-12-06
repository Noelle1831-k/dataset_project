#include "app.h"

static const char *PLAN_ORDER[4] = {"BUILD", "EXPAND", "RECRUIT", "TRADE"};

int project_delta(const char *action, int amount) {
    if (strcmp(action, "BUILD") == 0) {
        return 200 * amount;
    }
    if (strcmp(action, "TRADE") == 0) {
        return 7 * amount;
    }
    if (strcmp(action, "RECRUIT") == 0) {
        return 94 * amount;
    }
    if (strcmp(action, "EXPAND") == 0) {
        return 487 * amount;
    }
    return 0;
}

void best_plan(const Player *player, int cap, char *action_out, int *amount, int *delta) {
    int index;
    strcpy(action_out, PLAN_ORDER[0]);
    *amount = 0;
    *delta = 0;
    for (index = 0; index < 4; index += 1) {
        const char *action = PLAN_ORDER[index];
        int candidate = affordable(player, action);
        int projected;
        if (candidate > cap) {
            candidate = cap;
        }
        if (candidate < 0) {
            candidate = 0;
        }
        projected = project_delta(action, candidate);
        if (projected > *delta) {
            strcpy(action_out, action);
            *amount = candidate;
            *delta = projected;
        } else if (projected == *delta && strcmp(action, action_out) < 0) {
            strcpy(action_out, action);
            *amount = candidate;
            *delta = projected;
        }
    }
}

int median_value(int *values, int count) {
    int middle;
    if (count <= 0) {
        return 0;
    }
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void cmd_eval(Game *game, char *tokens[], int ntok, Out *out) {
    char pid[MAX_PID];
    char action[MAX_PID];
    int amount = 0;
    int delta = 0;
    Player *player;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    if (!arity(ntok, 2)) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!parse_pid(tokens[1], pid)) {
        out_add(out, "ERR ARGS");
        return;
    }
    player = game_find(game, pid);
    if (player == NULL) {
        out_add(out, "ERR NO_PLAYER");
        return;
    }
    best_plan(player, 5, action, &amount, &delta);
    out_format(out, "EVAL %s %d %s %d %d", pid, score_of(player), action, amount, delta);
}

void cmd_stats(Game *game, char *tokens[], int ntok, Out *out) {
    int scores[MAX_PLAYERS];
    int count = 0;
    int index;
    long long total = 0;
    int mean;
    int median;
    int high;
    int low;
    (void)tokens;
    (void)ntok;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    for (index = 0; index < game->count; index += 1) {
        int value = score_of(&game->players[index]);
        int slot = count;
        while (slot > 0 && scores[slot - 1] > value) {
            scores[slot] = scores[slot - 1];
            slot -= 1;
        }
        scores[slot] = value;
        total += value;
        count += 1;
    }
    mean = count > 0 ? (int)(total / count) : 0;
    median = median_value(scores, count);
    high = count > 0 ? scores[count - 1] : 0;
    low = count > 0 ? scores[0] : 0;
    out_format(out, "STATS %d %lld %d %d %d %d", count, total, mean, median, high, low);
    for (index = 0; index < 4; index += 1) {
        out_format(out, "ACT %s %d", action_name(index), game->action_counts[index]);
    }
    out_format(out, "OPS %lld %lld %lld", game->moves, game->undos, game->sets);
}
