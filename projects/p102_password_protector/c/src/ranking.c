#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void rank_report(Vault *vault, char tokens[][TOKEN_SIZE], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!parse_int_token(tokens[1], 1, MAX_ID, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    Entry *ordered = NULL;
    if (vault->size > 0) {
        ordered = (Entry *)malloc((size_t)vault->size * sizeof(Entry));
        if (ordered == NULL) {
            printf("ERR ARG\n");
            return;
        }
        int i;
        for (i = 0; i < vault->size; i += 1) {
            entry_copy(&ordered[i], &vault->items[i]);
        }
        qsort(ordered, (size_t)vault->size, sizeof(Entry), compare_rank);
    }
    int selected = vault->size < limit ? vault->size : limit;
    printf("RANK %d\n", selected);
    int i;
    for (i = 0; i < selected; i += 1) {
        printf("RANKED %d %d %s %d\n", i + 1, ordered[i].id,
               ordered[i].service, ordered[i].score);
    }
    free(ordered);
}
