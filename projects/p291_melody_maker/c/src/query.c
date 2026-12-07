#include "app.h"

int query_select(const Store *st, int filtered, const char *lo_tok, const char *hi_tok, int *rows,
                 int max_rows, int *out_n)
{
    int lo = DUR_MIN;
    int hi = DUR_MAX;
    int pos;
    int count = 0;
    if (filtered) {
        int parsed_lo = 0;
        int parsed_hi = 0;
        if (!parse_int(lo_tok, &parsed_lo) || !parse_int(hi_tok, &parsed_hi)) {
            return 1;
        }
        if (parsed_lo > parsed_hi || parsed_hi < DUR_MIN || parsed_lo > DUR_MAX) {
            return 2;
        }
        lo = parsed_lo;
        hi = parsed_hi;
    }
    for (pos = 0; pos < st->count; pos += 1) {
        if (st->events[pos].dur < lo || st->events[pos].dur > hi) {
            continue;
        }
        if (count >= max_rows) {
            break;
        }
        rows[count] = pos;
        count += 1;
    }
    *out_n = count;
    return 0;
}

int query_render(const Store *st, const int *rows, int n, char *out, int cap)
{
    int used = 0;
    int i;
    used = sb_add(out, cap, used, "CNT %d", n);
    for (i = 0; i < n; i += 1) {
        int pos = rows[i];
        const Note *ev = &st->events[pos];
        used = sb_add(out, cap, used, "\nROW %d %s %d %d %d %lld", pos, ev->id, ev->pitch, ev->dur, ev->vel,
                      note_score(st, ev));
    }
    return used;
}
