#include "app.h"

static int compare_int(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int median_of(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int ordered[MAX_ITEMS];
    memcpy(ordered, values, (size_t)count * sizeof(int));
    qsort(ordered, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static int unique_name_count(const Store *store, const Entity **items,
                             int count) {
    const char *names[MAX_ITEMS];
    int unique = 0;
    (void)store;
    for (int i = 0; i < count; i += 1) {
        bool found = false;
        for (int j = 0; j < unique; j += 1) {
            if (strcmp(names[j], items[i]->name) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            names[unique] = items[i]->name;
            unique += 1;
        }
    }
    return unique;
}

void cmd_stats(const Store *store, Token *args, int argc) {
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    const char *habitat = args[0];
    if (strcmp(habitat, "ALL") != 0 && !is_habitat(habitat)) {
        printf("ERR DOMAIN\n");
        return;
    }
    const Entity *items[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < store->size; i += 1) {
        const Entity *entity = &store->items[i];
        if (strcmp(habitat, "ALL") == 0 ||
            strcmp(entity->habitat, habitat) == 0) {
            items[count] = entity;
            count += 1;
        }
    }
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    int total_rarity = 0;
    int total_sightings = 0;
    int minimum = 101;
    int maximum = 0;
    int rarities[MAX_ITEMS];
    for (int i = 0; i < count; i += 1) {
        total_rarity += items[i]->rarity;
        total_sightings += items[i]->count;
        rarities[i] = items[i]->rarity;
        if (items[i]->rarity < minimum) {
            minimum = items[i]->rarity;
        }
        if (items[i]->rarity > maximum) {
            maximum = items[i]->rarity;
        }
    }
    int mean = total_rarity / count;
    int median = median_of(rarities, count);
    int unique = unique_name_count(store, items, count);
    printf("STATS %d %d %d %d %d %d %d %d\n", count, total_rarity, mean,
           median, minimum, maximum, unique, total_sightings);
}
