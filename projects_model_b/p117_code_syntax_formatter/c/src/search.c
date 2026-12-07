#include "common.h"

int srch_select(const Document *docs, int count, const char *lang,
                const char *grade, Document *out, int capacity) {
    int selected = 0;
    for (int index = 0; index < count; index += 1) {
        if (lang != NULL && strcmp(docs[index].lang, lang) != 0) {
            continue;
        }
        if (grade != NULL && strcmp(docs[index].grade, grade) != 0) {
            continue;
        }
        if (selected < capacity) {
            if (&out[selected] != &docs[index]) {
                dom_clone(&docs[index], &out[selected]);
            }
            selected += 1;
        }
    }
    return selected;
}

static int compare_documents(const void *left, const void *right) {
    const Document *first = (const Document *)left;
    const Document *second = (const Document *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    int comparison = strcmp(first->ident, second->ident);
    if (comparison < 0) return -1;
    if (comparison > 0) return 1;
    return 0;
}

void srch_rank(Document *docs, int count) {
    if (count > 1) {
        qsort(docs, (size_t)count, sizeof(Document), compare_documents);
    }
}

int srch_top(Document *docs, int count, int limit) {
    (void)docs;
    if (limit <= 0) {
        return 0;
    }
    return count < limit ? count : limit;
}
