#include "app.h"

static const char *winner_of(const ArenaState *st) {
    int red = store_team_score(st, "RED");
    int blue = store_team_score(st, "BLUE");
    if (red > blue) {
        return "RED";
    }
    if (blue > red) {
        return "BLUE";
    }
    return "DRAW";
}

int do_stats(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    int red = store_team_score(st, "RED");
    int blue = store_team_score(st, "BLUE");
    int best = 0;
    int i;
    (void)max_out;
    if (toks->count != 1) {
        fmt_line(out[0], "ERR ARGS");
        return 1;
    }
    for (i = 0; i < st->count; i += 1) {
        if (st->fighters[i].score > best) {
            best = st->fighters[i].score;
        }
    }
    fmt_line(out[0], "STATS %d %d %d %d %d %d %d %d %s %d", st->tick,
             store_alive_count(st, "RED"), store_alive_count(st, "BLUE"),
             st->red_caps, st->blue_caps, st->total_dmg, red, blue,
             winner_of(st), best);
    return 1;
}
