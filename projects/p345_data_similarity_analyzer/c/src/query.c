#include "app.h"

void summarize(const Dataset *dataset, int *total, int *unique_count, char *top) {
    char names[MAX_TOKENS][TOKEN_LEN + 1];
    int counts[MAX_TOKENS];
    int kinds = collect_counts(dataset, names, counts);
    *total = dataset->total;
    *unique_count = kinds;
    strcpy(top, "-");
    int best = 0;
    for (int index = 0; index < kinds; index += 1) {
        if (counts[index] > best || (counts[index] == best && strcmp(names[index], top) < 0)) {
            best = counts[index];
            strcpy(top, names[index]);
        }
    }
}

void cmd_get(Store *store, char (*args)[WORD_LEN + 1], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        printf("ERR ARG\n");
        return;
    }
    Dataset *dataset = store_get(store, ds_id);
    if (dataset == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    int total = 0;
    int unique = 0;
    char top[TOKEN_LEN + 1];
    summarize(dataset, &total, &unique, top);
    printf("DATASET %s %d %d %s\n", ds_id, total, unique, top);
}

void cmd_list(Store *store, char (*args)[WORD_LEN + 1], int argc) {
    (void)args;
    if (argc != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    Dataset *sorted[MAX_DATASETS];
    int count = store_collect_sorted(store, sorted);
    printf("COUNT %d\n", count);
    for (int index = 0; index < count; index += 1) {
        int total = 0;
        int unique = 0;
        char top[TOKEN_LEN + 1];
        summarize(sorted[index], &total, &unique, top);
        printf("ITEM %s %d %d\n", sorted[index]->ds_id, total, unique);
    }
}
