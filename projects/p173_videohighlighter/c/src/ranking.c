#include "app.h"

int cmp_rank(const void *pa, const void *pb) {
    const Clip *a = (const Clip *)pa;
    const Clip *b = (const Clip *)pb;
    if (a->score != b->score) {
        return (a->score > b->score) ? -1 : 1;
    }
    int span_a = clip_duration(a);
    int span_b = clip_duration(b);
    if (span_a != span_b) {
        return (span_a < span_b) ? -1 : 1;
    }
    if (a->start != b->start) {
        return (a->start < b->start) ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

bool overlaps(const Clip *a, const Clip *b) {
    if (a->start >= b->end) {
        return false;
    }
    if (b->start >= a->end) {
        return false;
    }
    return true;
}

int gather_eligible(const Store *store, Clip *pool) {
    int n = 0;
    int i = 0;
    while (i < store->count) {
        const Clip *clip = &store->clips[i];
        if (clip->score >= store->min_score) {
            pool[n] = *clip;
            n += 1;
        }
        i += 1;
    }
    qsort(pool, (size_t)n, sizeof(Clip), cmp_rank);
    return n;
}

void cmd_build(const Store *store, char **tokens, int ntok, Out *out) {
    if (tokens == NULL) {
        out_add(out, "ERR CMD");
        return;
    }
    Clip pool[STORE_CAPACITY];
    Clip chosen[STORE_CAPACITY];
    int pool_size = 0;
    int nchosen = 0;
    int total = 0;
    int score_sum = 0;
    int avg = 0;
    if (ntok != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    pool_size = gather_eligible(store, pool);
    int i = 0;
    while (i < pool_size) {
        const Clip *clip = &pool[i];
        if (nchosen >= store->max_clips) {
            break;
        }
        if (total >= store->target_ms) {
            break;
        }
        int span = clip_duration(clip);
        if (total + span > store->target_ms) {
            i += 1;
            continue;
        }
        bool clash = false;
        int j = 0;
        while (j < nchosen) {
            if (overlaps(clip, &chosen[j])) {
                clash = true;
                break;
            }
            j += 1;
        }
        if (clash) {
            i += 1;
            continue;
        }
        chosen[nchosen] = *clip;
        nchosen += 1;
        total += span;
        i += 1;
    }
    i = 0;
    while (i < nchosen) {
        score_sum += chosen[i].score;
        i += 1;
    }
    if (nchosen > 0) {
        avg = score_sum / nchosen;
    }
    out_addf(out, "REEL %d %d %d %d %d", nchosen, total, score_sum, avg, store_count(store) - nchosen);
    i = 0;
    while (i < nchosen) {
        out_addf(out, "H %s %d %d %d", chosen[i].id, chosen[i].start, chosen[i].end, chosen[i].score);
        i += 1;
    }
}
