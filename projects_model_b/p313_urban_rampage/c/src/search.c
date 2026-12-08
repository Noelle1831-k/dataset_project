#include "common.h"

static int srch_cmp(const void *left, const void *right) {
    const Vigilante *a = (const Vigilante *)left;
    const Vigilante *b = (const Vigilante *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->captures != b->captures) {
        return a->captures > b->captures ? -1 : 1;
    }
    if (a->skill != b->skill) {
        return a->skill > b->skill ? -1 : 1;
    }
    if (a->stealth != b->stealth) {
        return a->stealth > b->stealth ? -1 : 1;
    }
    return strcmp(a->vid, b->vid);
}

bool srch_passes(const Vigilante *vig, int64_t min_score, int64_t max_heat) {
    if (vig->score < min_score) {
        return false;
    }
    if (vig->heat > max_heat) {
        return false;
    }
    return true;
}

int srch_filter(const Vigilante *roster, int count, int64_t min_score,
                int64_t max_heat, Vigilante *out, int cap) {
    int i;
    int used = 0;
    for (i = 0; i < count; i += 1) {
        if (used >= cap) {
            break;
        }
        if (srch_passes(&roster[i], min_score, max_heat)) {
            out[used] = roster[i];
            used += 1;
        }
    }
    return used;
}

void srch_order(Vigilante *roster, int count) {
    qsort(roster, (size_t)count, sizeof(Vigilante), srch_cmp);
}

int srch_top_k(const Vigilante *roster, int count, int64_t k, int64_t min_score,
               int64_t max_heat, Vigilante *out, int cap) {
    Vigilante picked[MAX_ENTITIES];
    int used = srch_filter(roster, count, min_score, max_heat, picked, MAX_ENTITIES);
    int take;
    int i;
    srch_order(picked, used);
    take = (int)(k < (int64_t)used ? k : (int64_t)used);
    if (take > cap) {
        take = cap;
    }
    for (i = 0; i < take; i += 1) {
        out[i] = picked[i];
    }
    return take;
}

void srch_render_ranked(const Registry *reg, int64_t k, int64_t min_score,
                        int64_t max_heat, LineBuf *out) {
    Vigilante roster[MAX_ENTITIES];
    Vigilante picked[MAX_ENTITIES];
    int total = reg_all(reg, roster, MAX_ENTITIES);
    int count = srch_top_k(roster, total, k, min_score, max_heat, picked, MAX_ENTITIES);
    int i;
    lb_add(out, "OK LEADERBOARD count=%d", count);
    for (i = 0; i < count; i += 1) {
        lb_add(out, "RANK i=%d id=%s score=%lld captures=%lld heat=%lld",
               i + 1, picked[i].vid, (long long)picked[i].score,
               (long long)picked[i].captures, (long long)picked[i].heat);
    }
}
