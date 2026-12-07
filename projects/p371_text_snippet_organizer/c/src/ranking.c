#include "app.h"

bool ranks_before(const Item *left, const Item *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->chars != right->chars) {
        return left->chars < right->chars;
    }
    return strcmp(left->id, right->id) < 0;
}

void sort_items(Item *arr, int n) {
    for (int i = 1; i < n; i++) {
        Item cur = arr[i];
        int j = i - 1;
        while (j >= 0 && ranks_before(&cur, &arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cur;
    }
}

void op_top(Store *st, const Tokens *args) {
    if (args->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int k = 0;
    if (!parse_int(args->words[0], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(k, 0, 100)) {
        printf("ERR ARG\n");
        return;
    }
    const char *tag = args->words[1];
    if (strcmp(tag, "*") != 0 && !valid_tag(tag)) {
        printf("ERR ARG\n");
        return;
    }
    Item pool[MAX_SNIPPETS];
    int n = store_list(st, tag, pool, MAX_SNIPPETS);
    sort_items(pool, n);
    int take = k;
    if (take > n) {
        take = n;
    }
    printf("TOPK %d\n", take);
    for (int i = 0; i < take; i++) {
        printf("R%d %s %d %d\n", i + 1, pool[i].id, pool[i].score, pool[i].chars);
    }
}
