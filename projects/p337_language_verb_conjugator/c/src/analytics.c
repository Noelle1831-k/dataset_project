#include "app.h"

int collected(const Store *store, const char *lang, int *out) {
    if (strcmp(lang, "*") == 0) {
        return store_order(store, out);
    }
    int n = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].lang, lang) == 0) {
            out[n] = i;
            n += 1;
        }
    }
    return n;
}

int count_langs(const Store *store, const int *idx, int n, const char *lang) {
    if (strcmp(lang, "*") != 0) {
        return n > 0 ? 1 : 0;
    }
    char seen[LANG_COUNT][8];
    int found = 0;
    int order[MAX_VERBS];
    int total = store_order(store, order);
    for (int i = 0; i < total; i += 1) {
        const char *code = store->items[order[i]].lang;
        int known = 0;
        for (int j = 0; j < found; j += 1) {
            if (strcmp(seen[j], code) == 0) {
                known = 1;
            }
        }
        if (!known && found < LANG_COUNT) {
            strcpy(seen[found], code);
            found += 1;
        }
    }
    (void)idx;
    (void)n;
    return found;
}

int count_group(const Store *store, const int *idx, int n, const char *group) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        if (strcmp(store->items[idx[i]].group, group) == 0) {
            total += 1;
        }
    }
    return total;
}

int count_overrides(const Store *store, const int *idx, int n) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        const Verb *verb = &store->items[idx[i]];
        for (int slot = 0; slot < OVR_SLOTS; slot += 1) {
            if (verb->ovr[slot][0] != '\0') {
                total += 1;
            }
        }
    }
    return total;
}

void length_summary(const Store *store, const int *idx, int n,
                    int *mean, int *low, int *high, int *median) {
    *mean = 0;
    *low = 0;
    *high = 0;
    *median = 0;
    if (n == 0) {
        return;
    }
    int lengths[MAX_VERBS];
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        lengths[i] = (int)strlen(store->items[idx[i]].inf);
        total += lengths[i];
    }
    for (int i = 1; i < n; i += 1) {
        int pick = lengths[i];
        int j = i - 1;
        while (j >= 0 && lengths[j] > pick) {
            lengths[j + 1] = lengths[j];
            j -= 1;
        }
        lengths[j + 1] = pick;
    }
    *mean = total / n;
    *low = lengths[0];
    *high = lengths[n - 1];
    *median = lengths[(n - 1) / 2];
}

void render(const Store *store, const char *lang) {
    int idx[MAX_VERBS];
    int n = collected(store, lang, idx);
    int mean = 0;
    int low = 0;
    int high = 0;
    int median = 0;
    length_summary(store, idx, n, &mean, &low, &high, &median);
    printf("VERBS %d\n", n);
    printf("LANGS %d\n", count_langs(store, idx, n, lang));
    printf("GROUPS %d %d %d %d\n", count_group(store, idx, n, "ar"),
           count_group(store, idx, n, "er"), count_group(store, idx, n, "ir"),
           count_group(store, idx, n, "irr"));
    printf("FORMS %d\n", count_overrides(store, idx, n));
    printf("LEN %d %d %d %d\n", mean, low, high, median);
}
