#include "app.h"

static void log_lines(State *st, int wanted, char *out, size_t cap) {
    int total = st->nactions;
    int start = total - wanted;
    if (start < 0) {
        start = 0;
    }
    int idx = start;
    while (idx < total) {
        Action *item = &st->actions[idx];
        out_line(out, cap, "LOG %d %s %s", item->seq, item->label, item->detail);
        idx += 1;
    }
    out_line(out, cap, "OK LOG n=%d", total - start);
}

void cmd_query(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n < 2 || n > 3) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (n == 3) {
        if (strcmp(toks[1], "LOG") != 0) {
            out_line(out, cap, "ERR E_ARGS");
            return;
        }
        int wanted = 0;
        if (!parse_int(toks[2], &wanted)) {
            out_line(out, cap, "ERR E_ARGS");
            return;
        }
        if (wanted < 1 || wanted > 64) {
            out_line(out, cap, "ERR E_RANGE");
            return;
        }
        log_lines(st, wanted, out, cap);
        return;
    }
    int rid = 0;
    if (!parse_int(toks[1], &rid)) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (rid < 1) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    int idx = find_roll(st, rid);
    if (idx < 0) {
        out_line(out, cap, "ERR E_NOTFOUND");
        return;
    }
    Roll *rec = &st->rolls[idx];
    char body[MAX_DICE * 4];
    int used = 0;
    for (int i = 0; i < rec->ndice; i += 1) {
        if (i > 0) {
            body[used] = ',';
            used += 1;
        }
        used += snprintf(body + used, sizeof(body) - (size_t)used, "%d", rec->dice[i]);
    }
    body[used] = '\0';
    out_line(out, cap, "QUERY %d DICE=%s TOTAL=%d SCORE=%d KIND=%s",
             rec->id, body, rec->total, rec->score, rec->kind);
}
