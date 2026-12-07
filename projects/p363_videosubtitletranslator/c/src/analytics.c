#include "app.h"

int count_words(const char *text)
{
    int words = 0;
    int inside = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == ' ' || *p == '\t') {
            inside = 0;
            continue;
        }
        if (!inside) {
            words++;
            inside = 1;
        }
    }
    return words;
}

static void sort_ascending(int *values, int n)
{
    for (int i = 1; i < n; i++) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}

void cmd_stats(Store *s, const Tokens *t, Output *o)
{
    int durations[MAX_CUES];
    int total = 0;
    int translated = 0;
    int coverage = 0;
    int mean = 0;
    int median = 0;
    int words = 0;
    int best_score = 0;
    Cue *best = NULL;
    if (t->count != 2) {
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
    if (p->cue_count == 0) {
        out_add(o, "STATS 0 0 0 0 0 0 0 0");
        return;
    }
    for (int i = 0; i < p->cue_count; i++) {
        Cue *c = &p->cues[i];
        int span = c->end - c->start;
        durations[i] = span;
        total += span;
        words += count_words(c->text);
        if (cue_translation(c, p->dst) != NULL) {
            translated++;
        }
    }
    sort_ascending(durations, p->cue_count);
    coverage = translated * 10000 / p->cue_count;
    mean = total / p->cue_count;
    median = durations[(p->cue_count - 1) / 2];
    best = best_cue(p, p->dst, &best_score);
    out_add(o, "STATS %d %d %d %d %d %d %d %d", p->cue_count, translated,
            coverage, mean, median, words, best != NULL ? best->idx : 0,
            best_score);
}
