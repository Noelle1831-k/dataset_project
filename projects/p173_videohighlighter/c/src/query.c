#include "app.h"

int cmp_id(const void *pa, const void *pb) {
    const Clip *a = (const Clip *)pa;
    const Clip *b = (const Clip *)pb;
    return strcmp(a->id, b->id);
}

int clip_duration(const Clip *clip) {
    return clip->end - clip->start;
}

void cmd_list(const Store *store, char **tokens, int ntok, Out *out) {
    Clip rows[STORE_CAPACITY];
    int nrows = 0;
    int i = 0;
    long long lo = 0;
    long long hi = MAX_SCORE;
    if (ntok == 3) {
        Parsed bound_lo = classify_int(tokens[1], 0, MAX_SCORE);
        if (bound_lo.code != PARSE_OK) {
            out_addf(out, "ERR %s", parse_code_label(bound_lo.code));
            return;
        }
        Parsed bound_hi = classify_int(tokens[2], 0, MAX_SCORE);
        if (bound_hi.code != PARSE_OK) {
            out_addf(out, "ERR %s", parse_code_label(bound_hi.code));
            return;
        }
        if (bound_lo.value > bound_hi.value) {
            out_add(out, "ERR RANGE");
            return;
        }
        lo = bound_lo.value;
        hi = bound_hi.value;
    } else if (ntok != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    while (i < store->count) {
        const Clip *clip = &store->clips[i];
        if (clip->score >= (int)lo && clip->score <= (int)hi) {
            rows[nrows] = *clip;
            nrows += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)nrows, sizeof(Clip), cmp_id);
    out_addf(out, "LIST %d", nrows);
    i = 0;
    while (i < nrows) {
        out_addf(out, "C %s %d %d %d", rows[i].id, rows[i].start, rows[i].end, rows[i].score);
        i += 1;
    }
}
