#include "app.h"

static int compare_entries(const void *left_ptr, const void *right_ptr) {
    const RankEntry *left = (const RankEntry *)left_ptr;
    const RankEntry *right = (const RankEntry *)right_ptr;
    if (left->score != right->score) {
        if (left->score > right->score) {
            return -1;
        }
        return 1;
    }
    return strcmp(left->id, right->id);
}

int rank_docs(State *state, const char *type, int limit, RankEntry *out, int max_entries) {
    Doc *matches[MAX_DOCS];
    int found = docs_of_type(state, type, matches, MAX_DOCS);
    if (found > max_entries) {
        found = max_entries;
    }
    int i = 0;
    while (i < found) {
        copy_text(out[i].id, matches[i]->id, MAX_ID);
        out[i].score = doc_score(matches[i]);
        i += 1;
    }
    qsort(out, (size_t)found, sizeof(RankEntry), compare_entries);
    if (limit >= 0 && found > limit) {
        found = limit;
    }
    return found;
}
