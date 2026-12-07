#include "app.h"

int text_score(const char *text)
{
    int words = 0;
    int letters = 0;
    int vowels = 0;
    int digits = 0;
    int inside = 0;
    int value = 0;
    for (const char *p = text; *p != '\0'; p++) {
        char ch = *p;
        char low;
        if (ch == ' ') {
            inside = 0;
            continue;
        }
        if (!inside) {
            words++;
            inside = 1;
        }
        low = ch;
        if (low >= 'A' && low <= 'Z') {
            low = (char)(low - 'A' + 'a');
        }
        if (low >= 'a' && low <= 'z') {
            letters++;
            if (low == 'a' || low == 'e' || low == 'i' || low == 'o' || low == 'u') {
                vowels++;
            }
        } else if (ch >= '0' && ch <= '9') {
            digits++;
        }
    }
    value = words * 40 + letters * 2 + vowels * 3 - digits * 8;
    if (value < 0) {
        value = 0;
    }
    return value;
}

int cue_score(Cue *c, const char *lang)
{
    Translation *tr = cue_translation(c, lang);
    if (tr == NULL) {
        return 0;
    }
    return text_score(tr->text);
}

int rank_cues(Cue **dest, Cue *src, int n, const char *lang, int limit)
{
    int count = 0;
    int shown = 0;
    for (int i = 0; i < n; i++) {
        Cue *c = &src[i];
        int sc = cue_score(c, lang);
        int pos = count;
        while (pos > 0) {
            Cue *prev = dest[pos - 1];
            int ps = cue_score(prev, lang);
            int after = 0;
            if (ps < sc) {
                after = 1;
            } else if (ps > sc) {
                after = 0;
            } else if (prev->start > c->start) {
                after = 1;
            } else if (prev->start < c->start) {
                after = 0;
            } else {
                after = prev->idx > c->idx;
            }
            if (!after) {
                break;
            }
            dest[pos] = prev;
            pos--;
        }
        dest[pos] = c;
        count++;
    }
    shown = count < limit ? count : limit;
    return shown;
}

Cue *best_cue(Project *p, const char *lang, int *score)
{
    Cue *best = NULL;
    int best_score = -1;
    for (int i = 0; i < p->cue_count; i++) {
        Cue *c = &p->cues[i];
        int sc = cue_score(c, lang);
        if (sc > best_score) {
            best = c;
            best_score = sc;
        } else if (sc == best_score && best != NULL) {
            if (c->start < best->start ||
                (c->start == best->start && c->idx < best->idx)) {
                best = c;
            }
        }
    }
    if (best == NULL) {
        *score = 0;
        return NULL;
    }
    *score = best_score;
    return best;
}
