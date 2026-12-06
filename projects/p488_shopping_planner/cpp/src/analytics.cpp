#include "app.hpp"

long long lineDiscount(const Item &item) {
    if (item.qty < 5) {
        return 0;
    }
    return (long long)item.qty * item.price * 5 / 100;
}

void handleTotal(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (findList(listId) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    int lines = 0;
    int qtySum = 0;
    long long subtotal = 0;
    long long discount = 0;
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].list_id != listId || items[pos].done != 0) {
            continue;
        }
        lines += 1;
        qtySum += items[pos].qty;
        subtotal += (long long)items[pos].qty * items[pos].price;
        discount += lineDiscount(items[pos]);
    }
    long long payable = subtotal - discount;
    printf("TOTAL %d %d %d %lld %lld %lld\n", listId, lines, qtySum, subtotal, discount, payable);
}

void handleStats(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (findList(listId) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    vector<Item> entries = itemsOfList(listId);
    int total = (int)entries.size();
    int checked = 0;
    vector<long long> prices;
    vector<string> cats;
    for (size_t pos = 0; pos < entries.size(); ++pos) {
        if (entries[pos].done == 1) {
            checked += 1;
        }
        prices.push_back(entries[pos].price);
        if (find(cats.begin(), cats.end(), entries[pos].category) == cats.end()) {
            cats.push_back(entries[pos].category);
        }
    }
    sort(prices.begin(), prices.end());
    long long low = 0;
    long long median = 0;
    long long high = 0;
    long long average = 0;
    if (total > 0) {
        low = prices[0];
        high = prices[(size_t)(total - 1)];
        median = prices[(size_t)((total - 1) / 2)];
        long long sum = 0;
        for (size_t pos = 0; pos < prices.size(); ++pos) {
            sum += prices[pos];
        }
        average = sum / total;
    }
    printf(
        "STATS %d %d %d %d %d %lld %lld %lld %lld\n",
        listId, total, checked, total - checked, (int)cats.size(), low, median, high, average
    );
}
