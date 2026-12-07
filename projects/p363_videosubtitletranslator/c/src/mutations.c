#include "app.h"

void cmd_new(Store *s, const Tokens *t, Output *o)
{
    int duration = 0;
    const char *code = NULL;
    if (t->count != 5) {
        out_err(o, "SYNTAX");
        return;
    }
    if (!valid_id(t->items[1]) || !valid_lang(t->items[2]) ||
        !valid_lang(t->items[3])) {
        out_err(o, "ARG");
        return;
    }
    code = parse_uint(t->items[4], 1, 1000000000, &duration);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    if (strcmp(t->items[2], t->items[3]) == 0) {
        out_err(o, "LANG");
        return;
    }
    if (store_get(s, t->items[1]) != NULL) {
        out_err(o, "EXISTS");
        return;
    }
    Project *p = store_new(s, t->items[1], t->items[2], t->items[3],
                           duration, &code);
    if (p == NULL) {
        out_err(o, code);
        return;
    }
    out_add(o, "OK NEW %s", p->pid);
}

void cmd_cue(Store *s, const Tokens *t, Output *o)
{
    int start = 0;
    int end = 0;
    char text[MAX_TEXT + 1];
    if (t->count < 5) {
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
    const char *code = parse_uint(t->items[2], 0, p->duration - 1, &start);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    code = parse_uint(t->items[3], 1, p->duration, &end);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    if (start >= end) {
        out_err(o, "RANGE");
        return;
    }
    if (!parse_text(t, 4, text)) {
        out_err(o, "TEXT");
        return;
    }
    if (p->cue_count >= MAX_CUES) {
        out_err(o, "CAPACITY");
        return;
    }
    project_record(p);
    Cue *c = project_add_cue(p, start, end, text);
    if (c == NULL) {
        out_err(o, "CAPACITY");
        return;
    }
    out_add(o, "OK CUE %d %d %d", c->idx, c->start, c->end);
}

void cmd_tr(Store *s, const Tokens *t, Output *o)
{
    int idx = 0;
    char text[MAX_TEXT + 1];
    if (t->count < 5) {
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
    const char *code = parse_uint(t->items[2], 1, 2147483647, &idx);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    if (!valid_lang(t->items[3])) {
        out_err(o, "LANG");
        return;
    }
    if (!parse_text(t, 4, text)) {
        out_err(o, "TEXT");
        return;
    }
    Cue *c = project_find(p, idx);
    if (c == NULL) {
        out_err(o, "NO_CUE");
        return;
    }
    if (cue_translation(c, t->items[3]) == NULL && c->tr_count >= MAX_TRANS) {
        out_err(o, "CAPACITY");
        return;
    }
    project_record(p);
    cue_set_translation(c, t->items[3], text);
    out_add(o, "OK TR %d %s %d", idx, t->items[3], cue_score(c, t->items[3]));
}

void cmd_del(Store *s, const Tokens *t, Output *o)
{
    int idx = 0;
    if (t->count != 3) {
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
    const char *code = parse_uint(t->items[2], 1, 2147483647, &idx);
    if (code != NULL) {
        out_err(o, code);
        return;
    }
    if (project_find(p, idx) == NULL) {
        out_err(o, "NO_CUE");
        return;
    }
    project_record(p);
    project_remove_cue(p, idx);
    out_add(o, "OK DEL %d", idx);
}
