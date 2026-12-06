#include "app.h"

static int count_words(const char *text) {
    int words = 0;
    int inside = 0;
    const char *p = text;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') {
            inside = 0;
        } else if (!inside) {
            inside = 1;
            words += 1;
        }
        p += 1;
    }
    return words;
}

void score_parts(const Doc *doc, int *chars, int *words, int *indent, int *empty) {
    int index = 0;
    *chars = 0;
    *words = 0;
    *indent = 0;
    *empty = 0;
    while (index < doc->line_count) {
        const char *line = doc->lines[index];
        size_t size = strlen(line);
        *chars += (int)size;
        *words += count_words(line);
        if (size == 0) {
            *empty += 1;
        } else if (line[0] == ' ' || line[0] == '\t') {
            *indent += 1;
        }
        index += 1;
    }
}

int score_doc(const Doc *doc) {
    int chars = 0;
    int words = 0;
    int indent = 0;
    int empty = 0;
    score_parts(doc, &chars, &words, &indent, &empty);
    return 5 * chars + 20 * doc->line_count + 7 * words + 3 * indent + 11 * empty;
}

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->score != right->score) {
        return right->score - left->score;
    }
    if (left->doc_id < right->doc_id) {
        return -1;
    }
    if (left->doc_id > right->doc_id) {
        return 1;
    }
    return 0;
}

int rank_docs(const Workspace *workspace, int limit, RankRow *rows, int capacity) {
    int index = 0;
    int total = workspace->count;
    if (total > capacity) {
        total = capacity;
    }
    while (index < total) {
        const Doc *doc = &workspace->docs[index];
        rows[index].score = score_doc(doc);
        rows[index].doc_id = doc->doc_id;
        rows[index].title = doc->title;
        index += 1;
    }
    qsort(rows, (size_t)total, sizeof(RankRow), compare_rows);
    if (total > limit) {
        total = limit;
    }
    return total;
}
