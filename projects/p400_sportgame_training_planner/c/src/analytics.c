#include "app.h"

int total_volume(const Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        total += item_volume(&store->items[index]);
        index += 1;
    }
    return total;
}

int total_tonnage(const Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        total += item_tonnage(&store->items[index]);
        index += 1;
    }
    return total;
}

int max_tonnage(const Store *store) {
    int best = 0;
    int index = 0;
    while (index < store->count) {
        int current = item_tonnage(&store->items[index]);
        if (current > best) {
            best = current;
        }
        index += 1;
    }
    return best;
}

int median_tonnage(const Store *store) {
    static int values[MAX_ITEMS];
    int count = store->count;
    int index = 0;
    while (index < count) {
        values[index] = item_tonnage(&store->items[index]);
        index += 1;
    }
    index = 1;
    while (index < count) {
        int current = values[index];
        int pos = index - 1;
        while (pos >= 0 && values[pos] > current) {
            values[pos + 1] = values[pos];
            pos -= 1;
        }
        values[pos + 1] = current;
        index += 1;
    }
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

void print_stats(const Store *store) {
    int count = store->count;
    int volume = total_volume(store);
    int mean_volume = 0;
    if (count > 0) {
        mean_volume = volume / count;
    }
    printf("STATS %d %d %d %d %d %d %d\n",
           count, volume, total_tonnage(store), store_used_cost(store),
           mean_volume, median_tonnage(store), max_tonnage(store));
}

void print_state(const Store *store) {
    printf("STATE %s %s %d %d %d\n",
           store->athlete, store->sport, store->capacity,
           store_used_cost(store), store->count);
}
