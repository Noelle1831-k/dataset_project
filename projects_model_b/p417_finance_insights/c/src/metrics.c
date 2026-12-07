#include "common.h"

static int cmp_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(const Txn *rows, int count) {
    if (count == 0) return 0;
    int64_t values[MAX_TXNS];
    for (int i = 0; i < count; i++) values[i] = rows[i].amount;
    qsort(values, (size_t)count, sizeof(int64_t), cmp_value);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

void met_top_category(const Txn *rows, int count, char out[25]) {
    int64_t best_total = -1;
    strcpy(out, "-");
    for (int i = 0; i < count; i++) {
        int64_t total = 0;
        for (int j = 0; j < count; j++) {
            if (strcmp(rows[i].category, rows[j].category) == 0) total += rows[j].amount;
        }
        if (total > best_total || (total == best_total && strcmp(rows[i].category, out) < 0)) {
            best_total = total;
            strcpy(out, rows[i].category);
        }
    }
}

int64_t met_savings_bps(const Account *account) {
    if (account->income == 0) return 0;
    int64_t net = account->income - account->expense;
    int64_t product = net * 10000;
    int64_t magnitude = product < 0 ? -product : product;
    int64_t quotient = magnitude / account->income;
    return net < 0 ? -quotient : quotient;
}

void met_render_report(const Account *account, const Txn *rows, int count) {
    char category[25];
    met_top_category(rows, count, category);
    printf("OK REPORT %s %" PRId64 " %" PRId64 " %" PRId64 " %d %" PRId64 " %" PRId64 " %s\n",
           account->account_id, account->income, account->expense,
           account->income - account->expense, count, met_median(rows, count),
           met_savings_bps(account), category);
}

void met_render_rankings(const Account *accounts, int count) {
    printf("OK TOP %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("RANK %d %s %" PRId64 " %" PRId64 " %" PRId64 "\n", i + 1,
               accounts[i].account_id, accounts[i].income - accounts[i].expense,
               accounts[i].income, accounts[i].expense);
    }
}
