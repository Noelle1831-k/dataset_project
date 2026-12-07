#include "app.h"

static char theme_names[MAX_GAMES][THEME_BUF];
static int theme_counts[MAX_GAMES];

static int theme_index(const char *theme, int used) {
    int index = 0;
    while (index < used) {
        if (strcmp(theme_names[index], theme) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

static int mean_of(const int *values, int count) {
    int total = 0;
    int index = 0;
    if (count == 0) {
        return 0;
    }
    while (index < count) {
        total += values[index];
        index += 1;
    }
    return total / count;
}

static const char *dominant_theme(int used) {
    const char *best = "";
    int best_count = 0;
    int index = 0;
    while (index < used) {
        int count = theme_counts[index];
        if (count > best_count ||
            (count == best_count && strcmp(theme_names[index], best) < 0)) {
            best = theme_names[index];
            best_count = count;
        }
        index += 1;
    }
    if (best_count == 0) {
        return "-";
    }
    return best;
}

void cmd_stats(Store *store, char **toks, int ntok, Out *out) {
    static int ratings[MAX_GAMES];
    static int complexities[MAX_GAMES];
    static int durations[MAX_GAMES];
    int used = 0;
    int index = 0;
    char line[OUT_LINE_LEN];
    (void)toks;
    if (ntok != 1) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    while (index < store->count) {
        const Game *game = &store->games[index];
        int slot = theme_index(game->theme, used);
        if (slot < 0) {
            slot = used;
            snprintf(theme_names[slot], THEME_BUF, "%s", game->theme);
            theme_counts[slot] = 1;
            used += 1;
        } else {
            theme_counts[slot] += 1;
        }
        ratings[index] = game->rating;
        complexities[index] = game->cx;
        durations[index] = game->dur;
        index += 1;
    }
    snprintf(line, sizeof line,
             "STATS games=%d adds=%d undos=%d themes=%d avg_rating=%d avg_cx=%d "
             "avg_dur=%d top=%s",
             store->count, store->adds, store->undos, used,
             mean_of(ratings, store->count), mean_of(complexities, store->count),
             mean_of(durations, store->count), dominant_theme(used));
    out_add(out, line);
}
