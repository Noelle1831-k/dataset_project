#include "app.h"

void project(const Receipt *receipt, char *out) {
    char day[16];
    format_date(receipt->date, day);
    sprintf(out, "REC %s %s %s %lld %s", receipt->rid, day,
            receipt->merchant, receipt->amount, receipt->category);
}

bool in_window(const Receipt *receipt, const char *category,
               long long date_lo, long long date_hi,
               long long amount_lo, long long amount_hi) {
    if (strcmp(category, "*") != 0 &&
        strcmp(receipt->category, category) != 0) {
        return false;
    }
    if (receipt->date < date_lo || receipt->date > date_hi) {
        return false;
    }
    if (receipt->amount < amount_lo || receipt->amount > amount_hi) {
        return false;
    }
    return true;
}

int scan(const Store *store, const char *category, long long date_lo,
         long long date_hi, long long amount_lo, long long amount_hi,
         Receipt *out) {
    int count = 0;
    for (int i = 0; i < store->count; i++) {
        if (in_window(&store->items[i], category, date_lo, date_hi,
                      amount_lo, amount_hi)) {
            out[count] = store->items[i];
            count++;
        }
    }
    return count;
}

int compare_ranked(const void *left, const void *right) {
    const Receipt *a = (const Receipt *)left;
    const Receipt *b = (const Receipt *)right;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

void handle_get(Store *store, char **args, int argc) {
    char rid[MAX_ID_LEN + 1];
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_id(args[0], rid)) {
        printf("ERR ID\n");
        return;
    }
    Receipt *receipt = store_get(store, rid);
    if (receipt == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    char line[128];
    project(receipt, line);
    printf("%s\n", line);
}

void handle_list(Store *store, char **args, int argc) {
    char category[MAX_CAT_LEN + 1];
    long long low = 0;
    long long high = 0;
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_category(args[0], true, category)) {
        printf("ERR NAME\n");
        return;
    }
    if (!parse_amount(args[1], true, &low)) {
        printf("ERR AMOUNT\n");
        return;
    }
    if (!parse_amount(args[2], true, &high)) {
        printf("ERR AMOUNT\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    Receipt found[CAPACITY];
    int count = scan(store, category, 0, 99999999, low, high, found);
    qsort(found, (size_t)count, sizeof(Receipt), compare_ranked);
    printf("LIST %d\n", count);
    for (int i = 0; i < count; i++) {
        char line[128];
        project(&found[i], line);
        printf("%s\n", line);
    }
}
