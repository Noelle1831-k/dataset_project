#include "app.h"

static int rank_before(const Player *a, const Player *b) {
    if (a->pts != b->pts) {
        return a->pts > b->pts;
    }
    if (a->fouls != b->fouls) {
        return a->fouls < b->fouls;
    }
    return strcmp(a->name, b->name) < 0;
}

void rank_lines(const Match *match, const char *text, Result *result) {
    int limit = 0;
    if (!parse_int_strict(text, 1, 32, &limit)) {
        result_add(result, "ERR ARGS");
        return;
    }
    Player ordered[MAX_PLAYERS];
    int count = match->player_count;
    for (int i = 0; i < count; i++) {
        ordered[i] = match->players[i];
    }
    for (int i = 1; i < count; i++) {
        Player key = ordered[i];
        int j = i - 1;
        while (j >= 0 && rank_before(&key, &ordered[j])) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = key;
    }
    int shown = limit < count ? limit : count;
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "RANK %d", shown);
    result_add(result, line);
    for (int i = 0; i < shown; i++) {
        snprintf(line, MAX_LINE, "%d %s pts=%d fouls=%d",
                 i + 1, ordered[i].name, ordered[i].pts, ordered[i].fouls);
        result_add(result, line);
    }
    result_add(result, "END");
}
