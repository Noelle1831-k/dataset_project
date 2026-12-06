#include "app.h"

int effective_topic_weight(const Store *st, const Article *art) {
    int tw = store_topic_weight(st, art->topic);
    int idx = 0;
    for (idx = 0; idx < st->source_count; idx += 1) {
        if (strcmp(st->source_keys[idx], art->source) == 0) {
            int sw = st->source_vals[idx];
            return (tw * 3 + sw) / 4;
        }
    }
    return tw;
}

int relevance(const Store *st, const Article *art) {
    int tw = effective_topic_weight(st, art);
    int words = art->words;
    int base_term = 0;
    int word_term = 0;
    int mark_term = 0;
    if (words > WORD_CAP) {
        words = WORD_CAP;
    }
    base_term = art->score * tw * 2;
    word_term = words * WORD_STEP;
    mark_term = art->bookmarked ? BOOKMARK_BONUS : 0;
    return (base_term + word_term + mark_term) / SCORE_SHIFT;
}

int rank_less(const Store *st, const Article *left, const Article *right) {
    int lr = relevance(st, left);
    int rr = relevance(st, right);
    if (lr != rr) {
        return lr > rr;
    }
    if (left->words != right->words) {
        return left->words > right->words;
    }
    return strcmp(left->aid, right->aid) < 0;
}

int top_k(const Store *st, int k, Article **out, int cap) {
    int i = 0;
    int j = 0;
    int picked = 0;
    for (i = 0; i < st->count && i < cap; i += 1) {
        out[i] = (Article *)&st->arts[i];
    }
    picked = st->count < cap ? st->count : cap;
    for (i = 1; i < picked; i += 1) {
        Article *cur = out[i];
        j = i - 1;
        while (j >= 0 && rank_less(st, cur, out[j]) != 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = cur;
    }
    if (k < picked) {
        picked = k;
    }
    return picked;
}
