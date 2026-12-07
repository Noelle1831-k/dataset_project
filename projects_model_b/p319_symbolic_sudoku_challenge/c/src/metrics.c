#include "common.h"

int met_progress_percent(int filled) {
    return (filled * 100) / 81;
}

int met_score(int filled, const char *difficulty, int moves, int hints, int undos, int solved) {
    int bonus = 300;
    int raw;
    if (strcmp(difficulty, "MEDIUM") == 0) bonus = 500;
    else if (strcmp(difficulty, "HARD") == 0) bonus = 800;
    raw = filled * 10 + bonus;
    if (solved) raw += 1000;
    raw -= moves * 2 + hints * 15 + undos * 5;
    return raw < 0 ? 0 : raw;
}

void met_format_check(char *out, size_t cap, const char *status, int filled,
                      int errors, int candidates, int score) {
    snprintf(out, cap, "CHECK status=%s filled=%d errors=%d candidates=%d score=%d",
             status, filled, errors, candidates, score);
}

void met_format_stats(char *out, size_t cap, const char *difficulty, int filled,
                      int errors, int candidates, int moves, int hints, int undos,
                      int score, int solved) {
    snprintf(out, cap,
             "STATS difficulty=%s filled=%d empty=%d errors=%d candidates=%d "
             "moves=%d hints=%d undos=%d progress=%d score=%d solved=%d",
             difficulty_text(difficulty), filled, 81 - filled, errors, candidates,
             moves, hints, undos, met_progress_percent(filled), score, solved ? 1 : 0);
}
