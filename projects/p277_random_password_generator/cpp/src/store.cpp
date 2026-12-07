#include "app.hpp"

using namespace std;

static const string UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const string LOWER = "abcdefghijklmnopqrstuvwxyz";
static const string DIGITS = "0123456789";
static const string SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/";
static const string AMBIGUOUS = "Il1O0o";

static bool is_ambiguous(char ch) {
    return AMBIGUOUS.find(ch) != string::npos;
}

void store_init(Store &store) {
    store.profiles.clear();
    store.seed = DEFAULT_SEED;
    store.prng = static_cast<uint32_t>(DEFAULT_SEED);
}

Profile *store_find(Store &store, const string &name) {
    for (size_t index = 0; index < store.profiles.size(); index += 1) {
        if (store.profiles[index].name == name) {
            return &store.profiles[index];
        }
    }
    return nullptr;
}

bool store_remove(Store &store, const string &name) {
    for (size_t index = 0; index < store.profiles.size(); index += 1) {
        if (store.profiles[index].name == name) {
            store.profiles.erase(store.profiles.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

void store_upsert(Store &store, const Profile &profile) {
    for (size_t index = 0; index < store.profiles.size(); index += 1) {
        if (store.profiles[index].name == profile.name) {
            store.profiles[index] = profile;
            return;
        }
    }
    if (static_cast<int>(store.profiles.size()) < MAX_PROFILES) {
        store.profiles.push_back(profile);
    }
}

void store_reset_seed(Store &store, int seed) {
    store.seed = seed;
    store.prng = static_cast<uint32_t>(seed);
}

uint32_t store_next_rand(Store &store) {
    uint32_t value = store.prng;
    value ^= value << 13;
    value ^= value >> 17;
    value ^= value << 5;
    store.prng = value;
    return value;
}

int store_rand_below(Store &store, int bound) {
    if (bound <= 0) {
        return 0;
    }
    return static_cast<int>(store_next_rand(store) %
                            static_cast<uint32_t>(bound));
}

int class_pool_text(int mask, int bit, int noambig, string &pool) {
    const string *base = &SYMBOLS;
    if (bit == 1) {
        base = &UPPER;
    } else if (bit == 2) {
        base = &LOWER;
    } else if (bit == 4) {
        base = &DIGITS;
    }
    pool.clear();
    if ((mask & bit) == 0) {
        return 0;
    }
    for (size_t index = 0; index < base->size(); index += 1) {
        char ch = (*base)[index];
        if (noambig == 0 || !is_ambiguous(ch)) {
            pool += ch;
        }
    }
    return static_cast<int>(pool.size());
}

int combined_pool_text(int mask, int noambig, string &pool) {
    pool.clear();
    for (int bit = 1; bit <= 8; bit *= 2) {
        string selected;
        class_pool_text(mask, bit, noambig, selected);
        pool += selected;
    }
    return static_cast<int>(pool.size());
}

int pool_size(int mask, int noambig) {
    string pool;
    return combined_pool_text(mask, noambig, pool);
}
