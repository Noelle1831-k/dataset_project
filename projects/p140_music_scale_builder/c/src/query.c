#include "app.h"

void query_show(State *st, const Tokens *t) {
    if (t->ntok != 2) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    Scale *scale = store_find(st, id);
    if (scale == NULL) {
        out_err("NOENT");
        return;
    }
    printf("SCALE %s %d %d %d %d\n", scale->id, scale->root, scale->lo, scale->hi, scale->ndeg);
    int prev = 0;
    for (int index = 0; index < scale->ndeg; index += 1) {
        int semitone = scale->deg[index];
        printf("DEG %d %d %d\n", index + 1, semitone, semitone - prev);
        prev = semitone;
    }
    int position = 0;
    for (int octave = scale->lo; octave <= scale->hi; octave += 1) {
        for (int index = 0; index < scale->ndeg; index += 1) {
            position += 1;
            int midi = 12 * (octave + 1) + scale->root + scale->deg[index];
            printf("PITCH %d %d\n", position, midi);
        }
    }
    int span = scale_span(scale);
    printf("SPAN %d\n", span);
    printf("CENTS %d\n", span * 100);
}

void query_list(State *st, const Tokens *t) {
    if (t->ntok != 2) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    int filter = -1;
    bool filtered = false;
    if (strcmp(t->tok[1], "*") != 0) {
        filtered = true;
        filter = cli_ranged(t, 1, 0, 11, &err);
        if (err != NULL) {
            out_err(err);
            return;
        }
    }
    int matched = 0;
    for (int index = 0; index < st->nscales; index += 1) {
        Scale *scale = &st->scales[index];
        if (filtered && scale->root != filter) {
            continue;
        }
        matched += 1;
        printf("SCALE %s %d %d %d %d\n", scale->id, scale->root, scale->lo, scale->hi, scale->ndeg);
    }
    printf("COUNT %d\n", matched);
}
