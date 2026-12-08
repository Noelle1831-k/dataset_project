#include "common.h"

#define SCORE_MIN 0
#define SCORE_MAX 9999
#define DELTA_MAX 500
#define ALERT_AT 1000

Player dom_make_player(int64_t pid, const char *name, const char *game) {
    Player player;
    memset(&player, 0, sizeof(player));
    player.pid = pid;
    snprintf(player.name, sizeof(player.name), "%s", name);
    snprintf(player.game, sizeof(player.game), "%s", game);
    player.score = SCORE_MIN;
    player.plays = 0;
    player.alive = true;
    return player;
}

int64_t dom_clamp_score(int64_t value) {
    if (value < SCORE_MIN) {
        return SCORE_MIN;
    }
    if (value > SCORE_MAX) {
        return SCORE_MAX;
    }
    return value;
}

void dom_apply_delta(Player *player, int64_t delta, int64_t *clamped, int64_t *alert) {
    int64_t before = player->score;
    int64_t raw = before + delta;
    int64_t after = dom_clamp_score(raw);
    *clamped = after == raw ? 0 : 1;
    player->score = after;
    player->plays += 1;
    *alert = (before < ALERT_AT && after >= ALERT_AT) ? 1 : 0;
}

bool dom_valid(const Player *player) {
    if (player->pid < 1 || player->pid > 999999) {
        return false;
    }
    if (player->name[0] == '\0' || player->game[0] == '\0') {
        return false;
    }
    if (player->score < SCORE_MIN || player->score > SCORE_MAX) {
        return false;
    }
    return player->plays >= 0;
}
