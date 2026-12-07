#include "app.h"

static Record rank_rows[MAX_ROWS];

static int compare_records(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->value != b->value) {
        if (a->value > b->value) {
            return -1;
        }
        return 1;
    }
    if (a->rid < b->rid) {
        return -1;
    }
    if (a->rid > b->rid) {
        return 1;
    }
    return 0;
}

void do_rank(Store *store, Tokens *tokens) {
    if (tokens->count != 3 && tokens->count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    int limit = 0;
    if (!parse_uint(tokens->words[2], &limit) || limit == 0) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const char *group = "";
    bool filtered = false;
    if (tokens->count == 4) {
        group = tokens->words[3];
        if (!is_ident(group)) {
            printf("ERR BAD_ARG\n");
            return;
        }
        filtered = true;
    }
    int count = collect_rows(dataset, group, rank_rows, MAX_ROWS, filtered);
    qsort(rank_rows, (size_t)count, sizeof(Record), compare_records);
    if (limit < count) {
        count = limit;
    }
    printf("OK RANK %d\n", count);
    int position = 1;
    int index = 0;
    while (index < count) {
        printf("RANK %d %d %s %d\n", position, rank_rows[index].rid,
               rank_rows[index].name, rank_rows[index].value);
        position += 1;
        index += 1;
    }
    printf("END\n");
}
