#include "app.h"

int match_prefix(const char *text, const char *prefix) {
    size_t plen = strlen(prefix);
    if (plen == 0) {
        return 1;
    }
    size_t tlen = strlen(text);
    if (plen > tlen) {
        return 0;
    }
    size_t idx = 0;
    while (idx < plen) {
        if (text[idx] != prefix[idx]) {
            return 0;
        }
        idx += 1;
    }
    return 1;
}

static int verb_less(const Verb *a, const Verb *b) {
    int cmp = strcmp(a->inf, b->inf);
    if (cmp != 0) {
        return cmp < 0;
    }
    return strcmp(a->vid, b->vid) < 0;
}

static void sort_indices(const Store *store, int *out, int n) {
    for (int i = 1; i < n; i += 1) {
        int pick = out[i];
        int j = i - 1;
        while (j >= 0 && verb_less(&store->items[pick], &store->items[out[j]])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = pick;
    }
}

int filter_verbs(const Store *store, const char *lang, const char *group,
                 const char *prefix, int *out) {
    int order[MAX_VERBS];
    int n = store_order(store, order);
    int m = 0;
    for (int i = 0; i < n; i += 1) {
        const Verb *verb = &store->items[order[i]];
        if (strcmp(lang, "*") != 0 && strcmp(verb->lang, lang) != 0) {
            continue;
        }
        if (strcmp(group, "*") != 0 && strcmp(verb->group, group) != 0) {
            continue;
        }
        if (!match_prefix(verb->inf, prefix)) {
            continue;
        }
        out[m] = order[i];
        m += 1;
    }
    sort_indices(store, out, m);
    return m;
}

int resolve_form(const Verb *verb, const char *tense, const char *person,
                 char *out) {
    return conjugate(verb, tense, person, out);
}
