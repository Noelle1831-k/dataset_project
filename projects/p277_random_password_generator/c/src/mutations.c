#include "app.h"

const char *add_profile(Store *store, History *history, const char *name,
                        int length, int classes, int noambig) {
    if (store_find(store, name) >= 0) {
        return "ERR EXISTS";
    }
    if (store->count >= MAX_PROFILES) {
        return "ERR FULL";
    }
    Profile *profile = &store->profiles[store->count];
    memset(profile, 0, sizeof(Profile));
    strncpy(profile->name, name, sizeof(profile->name) - 1);
    profile->length = length;
    profile->classes = classes;
    profile->noambig = noambig;
    store->count += 1;
    history_record(history, "ADD", name, NULL);
    return NULL;
}

const char *update_profile(Store *store, History *history, const char *name,
                           int length, int classes, int noambig) {
    int index = store_find(store, name);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    Profile before = store->profiles[index];
    store->profiles[index].length = length;
    store->profiles[index].classes = classes;
    store->profiles[index].noambig = noambig;
    history_record(history, "UPDATE", name, &before);
    return NULL;
}

const char *delete_profile(Store *store, History *history, const char *name) {
    int index = store_find(store, name);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    Profile before = store->profiles[index];
    store_remove(store, name);
    history_record(history, "DEL", name, &before);
    return NULL;
}

const char *generate_passwords(Store *store, const char *name, int count,
                               Stats *stats, char passwords[][MAX_PASSWORD]) {
    int profile_index = store_find(store, name);
    if (profile_index < 0) {
        return "ERR NOTFOUND";
    }
    Profile *profile = &store->profiles[profile_index];
    int round = 0;
    while (round < count) {
        char chars[MAX_PASSWORD];
        int used = 0;
        int bit = 1;
        while (bit <= 8) {
            char pool[MAX_TOKEN];
            int size = class_pool_text(profile->classes, bit, profile->noambig, pool);
            if (size > 0) {
                chars[used] = pool[store_rand_below(store, size)];
                used += 1;
            }
            bit *= 2;
        }
        char pool[MAX_TOKEN];
        int size = combined_pool_text(profile->classes, profile->noambig, pool);
        while (used < profile->length) {
            chars[used] = pool[store_rand_below(store, size)];
            used += 1;
        }
        int index = used - 1;
        while (index > 0) {
            int swap_at = store_rand_below(store, index + 1);
            char temporary = chars[index];
            chars[index] = chars[swap_at];
            chars[swap_at] = temporary;
            index -= 1;
        }
        chars[used] = '\0';
        strcpy(passwords[round], chars);
        PasswordInfo info = analyze_password(passwords[round]);
        stats_record(stats, &info);
        round += 1;
    }
    return NULL;
}
