#include "app.h"

long long line_discount(const Item *item) {
    if (item->qty < 5) {
        return 0;
    }
    return (long long)item->qty * item->price * 5 / 100;
}

void handle_total(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int list_id = 0;
    int pos = 0;
    int lines = 0;
    int qty_sum = 0;
    long long subtotal = 0;
    long long discount = 0;
    long long payable = 0;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].list_id != list_id || g_items[pos].done != 0) {
            continue;
        }
        lines += 1;
        qty_sum += g_items[pos].qty;
        subtotal += (long long)g_items[pos].qty * g_items[pos].price;
        discount += line_discount(&g_items[pos]);
    }
    payable = subtotal - discount;
    printf("TOTAL %d %d %d %lld %lld %lld\n", list_id, lines, qty_sum, subtotal, discount, payable);
}

void handle_stats(char tokens[][TOKEN_MAX], int count) {
    static Item entries[MAX_ITEMS];
    static long long prices[MAX_ITEMS];
    int ok = 0;
    int list_id = 0;
    int total = 0;
    int checked = 0;
    int cats = 0;
    int pos = 0;
    int scan = 0;
    int distinct = 0;
    long long low = 0;
    long long median = 0;
    long long high = 0;
    long long average = 0;
    long long sum = 0;
    long long key = 0;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    total = collect_items(list_id, entries, MAX_ITEMS);
    for (pos = 0; pos < total; ++pos) {
        if (entries[pos].done == 1) {
            checked += 1;
        }
        prices[pos] = entries[pos].price;
        distinct = 1;
        for (scan = 0; scan < pos; ++scan) {
            if (strcmp(entries[scan].category, entries[pos].category) == 0) {
                distinct = 0;
                break;
            }
        }
        if (distinct) {
            cats += 1;
        }
    }
    for (pos = 1; pos < total; ++pos) {
        key = prices[pos];
        scan = pos - 1;
        while (scan >= 0 && prices[scan] > key) {
            prices[scan + 1] = prices[scan];
            scan -= 1;
        }
        prices[scan + 1] = key;
    }
    if (total > 0) {
        low = prices[0];
        high = prices[total - 1];
        median = prices[(total - 1) / 2];
        for (pos = 0; pos < total; ++pos) {
            sum += prices[pos];
        }
        average = sum / total;
    }
    printf(
        "STATS %d %d %d %d %d %lld %lld %lld %lld\n",
        list_id, total, checked, total - checked, cats, low, median, high, average
    );
}
