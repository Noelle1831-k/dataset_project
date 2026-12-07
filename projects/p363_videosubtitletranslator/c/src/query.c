#include "app.h"

void cmd_view(Store *s, const Tokens *t, Output *o)
{
    int start = 0;
    int end = 0;
    int limit = 0;
    Cue picked[MAX_CUES];
    Cue *chosen[MAX_CUES];
    int matched = 0;
    int shown = 0;
    if (t->count != 6) {
        out_err(o, "SYNTAX");
        return;
    }
    if (!valid_id(t->items[1])) {
        out_err(o, "ARG");
        return;
    }
    Project *p = store_get(s, t->items[1]);
    if (p == NULL) {
        out_err(o, "NO_PROJECT");
        return;
    }
    if (!valid_lang(t->items[2])) {
        out_err(o, "LANG");
        return;
    }
    const char *code = parse_uint(t->items[3], 0, 1000000000, &start);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    code = parse_uint(t->items[4], 0, 1000000000, &end);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    if (start >= end) {
        out_err(o, "RANGE");
        return;
    }
    code = parse_uint(t->items[5], 1, 20, &limit);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    for (int i = 0; i < p->cue_count; i++) {
        Cue *c = &p->cues[i];
        if (c->start < end && c->end > start) {
            picked[matched] = *c;
            matched++;
        }
    }
    shown = rank_cues(chosen, picked, matched, t->items[2], limit);
    out_add(o, "VIEW %d %d", matched, shown);
    for (int i = 0; i < shown; i++) {
        Cue *c = chosen[i];
        Translation *tr = cue_translation(c, t->items[2]);
        const char *display = tr != NULL ? tr->text : c->text;
        out_add(o, "ROW %d %d %d %d %s", c->idx, c->start, c->end,
                cue_score(c, t->items[2]), display);
    }
}
