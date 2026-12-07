#include "app.h"

static const char UPPER[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char LOWER[] = "abcdefghijklmnopqrstuvwxyz";
static const char DIGITS[] = "0123456789";
static const char SYMBOLS[] = "!@#$%^&*()-_=+[]{};:,.?/";
static const char AMBIGUOUS[] = "Il1O0o";

static int is_ambiguous(char ch) {
    return strchr(AMBIGUOUS, ch) != NULL;
}

void store_init(Store *store) {
    store->count = 0;
    store->seed = DEFAULT_SEED;
    store->prng = (uint32_t)DEFAULT_SEED;
}

int store_find(Store *store, const char *name) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->profiles[index].name, name) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_remove(Store *store, const char *name) {
    int index = store_find(store, name);
    if (index < 0) {
        return 0;
    }
    int position = index;
    while (position + 1 < store->count) {
        store->profiles[position] = store->profiles[position + 1];
        position += 1;
    }
    store->count -= 1;
    return 1;
}

void store_upsert(Store *store, const Profile *profile) {
    int index = store_find(store, profile->name);
    if (index >= 0) {
        store->profiles[index] = *profile;
        return;
    }
    if (store->count < MAX_PROFILES) {
        store->profiles[store->count] = *profile;
        store->count += 1;
    }
}

void store_reset_seed(Store *store, int seed) {
    store->seed = seed;
    store->prng = (uint32_t)seed;
}

uint32_t store_next_rand(Store *store) {
    uint32_t value = store->prng;
    value ^= value << 13;
    value ^= value >> 17;
    value ^= value << 5;
    store->prng = value;
    return value;
}

int store_rand_below(Store *store, int bound) {
    if (bound <= 0) {
        return 0;
    }
    return (int)(store_next_rand(store) % (uint32_t)bound);
}

int class_pool_text(int mask, int bit, int noambig, char *out) {
    const char *base = SYMBOLS;
    if (bit == 1) {
        base = UPPER;
    } else if (bit == 2) {
        base = LOWER;
    } else if (bit == 4) {
        base = DIGITS;
    }
    if ((mask & bit) == 0) {
        out[0] = '\0';
        return 0;
    }
    int length = 0;
    const char *cursor = base;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (noambig == 0 || !is_ambiguous(ch)) {
            out[length] = ch;
            length += 1;
        }
        cursor += 1;
    }
    out[length] = '\0';
    return length;
}

int combined_pool_text(int mask, int noambig, char *out) {
    int total = 0;
    int bit = 1;
    while (bit <= 8) {
        char selected[MAX_TOKEN];
        int length = class_pool_text(mask, bit, noambig, selected);
        int index = 0;
        while (index < length) {
            out[total] = selected[index];
            total += 1;
            index += 1;
        }
        bit *= 2;
    }
    out[total] = '\0';
    return total;
}

int pool_size(int mask, int noambig) {
    char pool[MAX_TOKEN];
    return combined_pool_text(mask, noambig, pool);
}
