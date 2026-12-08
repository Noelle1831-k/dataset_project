#include "common.h"

static const char *const DOM_METRICS[METRIC_COUNT] = {"speed", "agility", "accuracy"};

const char *dom_metric_name(int index) {
    return index >= 0 && index < METRIC_COUNT ? DOM_METRICS[index] : DOM_METRICS[0];
}

int dom_metric_index(const char *metric) {
    for (int i = 0; i < METRIC_COUNT; ++i) {
        if (strcmp(metric, DOM_METRICS[i]) == 0) {
            return i;
        }
    }
    return 0;
}

int64_t dom_total(const Player *player) {
    int64_t total = 0;
    for (int i = 0; i < METRIC_COUNT; ++i) {
        total += player->metrics[i];
    }
    return total;
}

void dom_best_metric(const Player *player, char *out) {
    const char *best = DOM_METRICS[0];
    int64_t best_score = player->metrics[0];
    for (int i = 0; i < METRIC_COUNT; ++i) {
        int64_t score = player->metrics[i];
        if (score > best_score ||
            (score == best_score && strcmp(DOM_METRICS[i], best) < 0)) {
            best = DOM_METRICS[i];
            best_score = score;
        }
    }
    snprintf(out, MAX_WORD + 1, "%s", best);
}

const char *dom_band(int64_t total) {
    if (total >= 240) {
        return "elite";
    }
    if (total >= 180) {
        return "steady";
    }
    return "developing";
}

void dom_snapshot(const Player *player, Snapshot *snap) {
    for (int i = 0; i < METRIC_COUNT; ++i) {
        snap->metrics[i] = player->metrics[i];
    }
}

void dom_restore(Player *player, const Snapshot *snap) {
    for (int i = 0; i < METRIC_COUNT; ++i) {
        player->metrics[i] = snap->metrics[i];
    }
}

void dom_init_player(Player *player, const char *name, const char *sport) {
    snprintf(player->name, sizeof(player->name), "%s", name);
    snprintf(player->sport, sizeof(player->sport), "%s", sport);
    for (int i = 0; i < METRIC_COUNT; ++i) {
        player->metrics[i] = 0;
    }
}
