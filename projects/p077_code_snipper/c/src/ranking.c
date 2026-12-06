#include "app.h"

typedef struct {
    int value;
    char id[MAX_ID_LEN + 1];
} Candidate;

int metric_value(const Snippet *snippet, const char *by) {
    if (strcmp(by, "lines") == 0) {
        return snippet_line_count(snippet);
    }
    if (strcmp(by, "tags") == 0) {
        return snippet_tag_count(snippet);
    }
    return snippet_score(snippet);
}

static int compare_candidates(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void rank_rows(Store *store, int k, const char *by, char rows[][ROW_MAX], int *count) {
    Candidate board[CAPACITY];
    int total = 0;
    *count = 0;
    for (int i = 0; i < store->count; i++) {
        Snippet *snippet = &store->items[i];
        board[total].value = metric_value(snippet, by);
        strcpy(board[total].id, snippet->id);
        total++;
    }
    qsort(board, (size_t)total, sizeof(Candidate), compare_candidates);
    if (k < total) {
        total = k;
    }
    for (int i = 0; i < total; i++) {
        snprintf(rows[i], ROW_MAX, "%d|%s|%d", i + 1, board[i].id, board[i].value);
        (*count)++;
    }
}
