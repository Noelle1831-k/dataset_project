#include "app.h"

void cmd_query(const Game *game, char **args, int argc, char *out) {
    long long pid = 0;
    Player *player = NULL;
    if (argc != 1) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 100000, &pid)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    player = game_find((Game *)game, (int)pid);
    if (player == NULL) {
        snprintf(out, OUT_CAP, "%s", ERR_NOT_FOUND);
        return;
    }
    snprintf(out, OUT_CAP, "OK QUERY %d %s %lld %lld %d",
             player->pid, player->name, player->tokens, player->score, player->rolls);
}

int filter_by_score(const Player *players, int count, long long minimum, Player *out, int cap) {
    int written = 0;
    int i = 0;
    while (i < count) {
        if (players[i].score >= minimum) {
            if (written < cap) {
                out[written] = players[i];
                written += 1;
            }
        }
        i += 1;
    }
    return written;
}

void tier_report(const Game *game, char *out, size_t cap) {
    size_t used = 0;
    int i = 0;
    if (game->tier_count < 1) {
        out[0] = '\0';
        return;
    }
    used = (size_t)snprintf(out, cap, "TIERS");
    while (i < game->tier_count && used < cap) {
        int room = (int)(cap - used);
        int added = snprintf(out + used, (size_t)room, " %d", game->tiers[i]);
        if (added <= 0) {
            break;
        }
        used += (size_t)added;
        i += 1;
    }
}

void cmd_state(const Game *game, const History *hist, char *out) {
    char tiers[256];
    snprintf(out, OUT_CAP, "OK STATE %lld %d %d %d %d",
             game->seed, game->tier_count, game->player_count,
             game->roll_count, hist_depth(hist));
    tier_report(game, tiers, sizeof(tiers));
    if (tiers[0] != '\0') {
        size_t used = strlen(out);
        snprintf(out + used, OUT_CAP - used, "\n%s", tiers);
    }
}
