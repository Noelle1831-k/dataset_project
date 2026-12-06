#include "app.h"

int score_of(const Article *article, int pref_bp) {
    long long base = (long long)article->quality * QUALITY_WEIGHT;
    base += (long long)article->freshness * FRESH_WEIGHT;
    base += (long long)pref_bp * PREF_WEIGHT;
    return (int)(base / SCORE_DIVISOR);
}

int better_rank(const Candidate *left, const Candidate *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->article->quality != right->article->quality) {
        return left->article->quality > right->article->quality;
    }
    if (left->article->freshness != right->article->freshness) {
        return left->article->freshness > right->article->freshness;
    }
    return strcmp(left->article->id, right->article->id) < 0;
}

void recommend(const Catalog *catalog, const char *user, int limit, char *out, size_t out_size) {
    Candidate chosen[MAX_ARTICLES];
    int chosen_count = 0;
    int i = 0;
    while (i < catalog->article_count) {
        const Article *article = &catalog->articles[i];
        Candidate candidate;
        candidate.article = article;
        candidate.score = score_of(article, pref_weight(catalog, user, article->topic));
        int pos = 0;
        while (pos < chosen_count) {
            if (better_rank(&candidate, &chosen[pos])) {
                break;
            }
            pos += 1;
        }
        if (pos < limit) {
            int tail = chosen_count;
            while (tail > pos) {
                chosen[tail] = chosen[tail - 1];
                tail -= 1;
            }
            chosen[pos] = candidate;
            chosen_count += 1;
            if (chosen_count > limit) {
                chosen_count = limit;
            }
        }
        i += 1;
    }
    if (chosen_count == 0) {
        snprintf(out, out_size, "REC NONE");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    if (out_size > 4) {
        memcpy(out, "REC", 3);
        used = 3;
        out[used] = '\0';
    }
    for (int slot = 0; slot < chosen_count; slot += 1) {
        const Candidate *item = &chosen[slot];
        char piece[64];
        snprintf(piece, sizeof(piece), " %s:%d", item->article->id, item->score);
        size_t length = strlen(piece);
        if (used + length + 1 <= out_size) {
            memcpy(out + used, piece, length);
            used += length;
            out[used] = '\0';
        }
    }
}
