#include "app.h"

typedef struct {
    const char *id;
    int score;
    int uniq;
} RankEntry;

static int compare_freq(const void *left, const void *right) {
    const WordFreq *a = (const WordFreq *)left;
    const WordFreq *b = (const WordFreq *)right;
    if (a->count != b->count) {
        return b->count - a->count;
    }
    return strcmp(a->word, b->word);
}

static int compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->uniq != b->uniq) {
        return b->uniq - a->uniq;
    }
    return strcmp(a->id, b->id);
}

int collect_freq(const Song *song, WordFreq *freqs, int cap) {
    int count = 0;
    int index;
    for (index = 0; index < song->nwords; index++) {
        int found = -1;
        int probe;
        for (probe = 0; probe < count; probe++) {
            if (strcmp(freqs[probe].word, song->words[index]) == 0) {
                found = probe;
                break;
            }
        }
        if (found >= 0) {
            freqs[found].count++;
        } else if (count < cap) {
            freqs[count].word = song->words[index];
            freqs[count].count = 1;
            count++;
        }
    }
    return count;
}

int uniqueness_bp(const Song *song) {
    WordFreq freqs[MAX_WORDS];
    int uniq;
    if (song->nwords == 0) {
        return 0;
    }
    uniq = collect_freq(song, freqs, MAX_WORDS);
    return uniq * 10000 / song->nwords;
}

void best_word(const Song *song, char *word_out, int cap, int *count_out) {
    WordFreq freqs[MAX_WORDS];
    int count = collect_freq(song, freqs, MAX_WORDS);
    if (count > 1) {
        qsort(freqs, (size_t)count, sizeof(WordFreq), compare_freq);
    }
    if (count == 0) {
        word_out[0] = '\0';
        *count_out = 0;
        return;
    }
    strncpy(word_out, freqs[0].word, (size_t)(cap - 1));
    word_out[cap - 1] = '\0';
    *count_out = freqs[0].count;
}

void do_top(Store *store, char **args, int argc) {
    WordFreq freqs[MAX_WORDS];
    Song *song;
    long limit = 0;
    int count;
    int index;
    if (argc != 2) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    song = store_get(store, args[0]);
    if (song == NULL) {
        out_err("NOTFOUND");
        return;
    }
    if (!parse_nonneg(args[1], &limit) || limit < 1) {
        out_err("NUM");
        return;
    }
    count = collect_freq(song, freqs, MAX_WORDS);
    if (count > 1) {
        qsort(freqs, (size_t)count, sizeof(WordFreq), compare_freq);
    }
    if (limit < count) {
        count = (int)limit;
    }
    for (index = 0; index < count; index++) {
        printf("TOP %d %s %d\n", index + 1, freqs[index].word, freqs[index].count);
    }
}

void do_rank(Store *store, char **args, int argc) {
    RankEntry entries[MAX_SONGS];
    Song *all[MAX_SONGS];
    long limit = 0;
    int total;
    int index;
    if (argc != 1) {
        out_err("ARGS");
        return;
    }
    if (!parse_nonneg(args[0], &limit) || limit < 1) {
        out_err("NUM");
        return;
    }
    total = store_all(store, all);
    for (index = 0; index < total; index++) {
        entries[index].id = all[index]->id;
        entries[index].score = sentiment(all[index]);
        entries[index].uniq = uniqueness_bp(all[index]);
    }
    if (total > 1) {
        qsort(entries, (size_t)total, sizeof(RankEntry), compare_rank);
    }
    if (limit < total) {
        total = (int)limit;
    }
    for (index = 0; index < total; index++) {
        printf("RANK %d %s %d %d\n", index + 1, entries[index].id,
               entries[index].score, entries[index].uniq);
    }
}
