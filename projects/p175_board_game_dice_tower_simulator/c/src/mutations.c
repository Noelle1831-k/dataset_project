#include "app.h"

void cmd_tier(Game *game, History *hist, char **args, int argc, char *out) {
    long long value = 0;
    int count = 0;
    if (argc != 1) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 9, &value)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    if (game->tier_count >= MAX_TIERS) {
        snprintf(out, OUT_CAP, "%s", ERR_CAP);
        return;
    }
    hist_push(hist, game);
    count = game_add_tier(game, (int)value);
    snprintf(out, OUT_CAP, "OK TIER %lld %d", value, count);
}

void cmd_add(Game *game, History *hist, char **args, int argc, char *out) {
    long long pid = 0;
    char name[32];
    if (argc != 2) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 100000, &pid)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    if (!app_parse_name(args[1], name, sizeof(name))) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (game_find(game, (int)pid) != NULL) {
        snprintf(out, OUT_CAP, "%s", ERR_DUP);
        return;
    }
    if (!game_capacity_ok(game)) {
        snprintf(out, OUT_CAP, "%s", ERR_CAP);
        return;
    }
    hist_push(hist, game);
    game_add_player(game, (int)pid, name);
    snprintf(out, OUT_CAP, "OK ADD %lld %s", pid, name);
}

void cmd_roll(Game *game, History *hist, char **args, int argc, char *out) {
    long long pid = 0;
    long long gain = 0;
    int d1 = 0;
    int d2 = 0;
    Player *player = NULL;
    if (argc != 1) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 100000, &pid)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    player = game_find(game, (int)pid);
    if (player == NULL) {
        snprintf(out, OUT_CAP, "%s", ERR_NOT_FOUND);
        return;
    }
    hist_push(hist, game);
    d1 = game_next_die(game);
    d2 = game_next_die(game);
    gain = (long long)(d1 + d2) + game_tier_sum(game);
    player->score += gain;
    player->rolls += 1;
    player->tokens += (long long)game->tier_count;
    game_record_roll(game, (int)pid, d1, d2, gain);
    snprintf(out, OUT_CAP, "OK ROLL %lld %d %d %lld", pid, d1, d2, gain);
}

void cmd_step(Game *game, History *hist, char **args, int argc, char *out) {
    long long pid = 0;
    long long spent = 0;
    long long gain = 0;
    Player *player = NULL;
    if (argc != 2) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 100000, &pid) ||
        !app_require_range(args[1], 1, 1000, &spent)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    player = game_find(game, (int)pid);
    if (player == NULL) {
        snprintf(out, OUT_CAP, "%s", ERR_NOT_FOUND);
        return;
    }
    if (game->tier_count < 1) {
        snprintf(out, OUT_CAP, "%s", ERR_NOTOWER);
        return;
    }
    if (player->tokens < spent) {
        snprintf(out, OUT_CAP, "%s", ERR_FUNDS);
        return;
    }
    hist_push(hist, game);
    gain = spent / 100 + (long long)game->tier_count;
    player->tokens -= spent;
    player->score += gain;
    player->rolls += 1;
    snprintf(out, OUT_CAP, "OK STEP %lld %lld %lld %lld", pid, spent, gain, player->score);
}

long long total_score(const Game *game) {
    long long total = 0;
    int i = 0;
    while (i < game->player_count) {
        total += game->players[i].score;
        i += 1;
    }
    return total;
}
