#include "common.h"

static int cmp_txn(const void *left, const void *right) {
    const Txn *a = (const Txn *)left;
    const Txn *b = (const Txn *)right;
    if (a->amount != b->amount) return a->amount > b->amount ? -1 : 1;
    return strcmp(a->txn_id, b->txn_id);
}

static int cmp_account(const void *left, const void *right) {
    const Account *a = (const Account *)left;
    const Account *b = (const Account *)right;
    int64_t net_a = a->income - a->expense;
    int64_t net_b = b->income - b->expense;
    if (net_a != net_b) return net_a > net_b ? -1 : 1;
    return strcmp(a->account_id, b->account_id);
}

int srch_filter(const Txn *input, int count, int kind, int64_t low, int64_t high,
                Txn *out, int capacity) {
    int selected = 0;
    for (int i = 0; i < count && selected < capacity; i++) {
        if (kind >= 0 && input[i].kind != kind) continue;
        if (input[i].amount < low || input[i].amount > high) continue;
        out[selected++] = input[i];
    }
    qsort(out, (size_t)selected, sizeof(Txn), cmp_txn);
    return selected;
}

int srch_rank(const Account *input, int count, int limit, Account *out, int capacity) {
    int copied = count < capacity ? count : capacity;
    memcpy(out, input, (size_t)copied * sizeof(Account));
    qsort(out, (size_t)copied, sizeof(Account), cmp_account);
    return copied < limit ? copied : limit;
}

void srch_render_filter(const Txn *rows, int count) {
    printf("OK FILTER %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("TX %s %s %s %" PRId64 " %s %" PRId64 "\n", rows[i].txn_id,
               rows[i].account_id, rows[i].kind == KIND_INCOME ? "income" : "expense",
               rows[i].amount, rows[i].category, dom_delta(&rows[i]));
    }
}
