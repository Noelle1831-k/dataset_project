#include "app.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void stats_line(const Store *store, const char *bid) {
    if (book_index(store, bid) < 0) {
        printf("ERR NO_BOOK\n");
        return;
    }
    Note *notes = (Note *)malloc(sizeof(Note) * (size_t)MAX_NOTES);
    if (notes == NULL) {
        return;
    }
    int count = notes_of(store, bid, notes, MAX_NOTES);
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        total += notes[i].words;
    }
    int avg = 0;
    if (count > 0) {
        avg = total / count;
    }
    int median = 0;
    if (count > 0) {
        int *words = (int *)malloc(sizeof(int) * (size_t)count);
        if (words != NULL) {
            for (int i = 0; i < count; i += 1) {
                words[i] = notes[i].words;
            }
            qsort(words, (size_t)count, sizeof(int), cmp_int);
            median = words[(count - 1) / 2];
            free(words);
        }
    }
    int span = chapter_span(notes, count);
    int tags = distinct_tags(notes, count);
    printf("STATS %d %d %d %d %d %d\n", count, total, avg, median, span, tags);
    free(notes);
}
