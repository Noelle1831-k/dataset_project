#include "app.h"

static const int GROUP_WEIGHT[4] = {1, 2, 3, 5};

static const char *const ENDINGS[4][5][6] = {
    {
        {"o", "as", "a", "amos", "ais", "an"},
        {"e", "aste", "o", "amos", "asteis", "aron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"aba", "abas", "aba", "abamos", "abais", "aban"},
        {"e", "es", "e", "emos", "eis", "en"},
    },
    {
        {"o", "es", "e", "emos", "eis", "en"},
        {"i", "iste", "io", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
    {
        {"o", "es", "e", "imos", "is", "en"},
        {"i", "iste", "io", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
    {
        {"o", "es", "e", "imos", "is", "en"},
        {"i", "iste", "o", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
};

int prefix_overlap(const char *form, const char *inf) {
    size_t limit = strlen(form);
    size_t ilen = strlen(inf);
    if (ilen < limit) {
        limit = ilen;
    }
    size_t idx = 0;
    while (idx < limit) {
        if (form[idx] != inf[idx]) {
            break;
        }
        idx += 1;
    }
    return (int)idx;
}

int conjugate(const Verb *verb, const char *tense, const char *person,
              char *out) {
    int ti = find_index(tense, TENSES, TENSE_COUNT);
    int pi = find_index(person, PERSONS, PERSON_COUNT);
    if (ti < 0 || pi < 0) {
        return 0;
    }
    int slot = ti * PERSON_COUNT + pi;
    if (verb->ovr[slot][0] != '\0') {
        strcpy(out, verb->ovr[slot]);
        return 1;
    }
    int gi = find_index(verb->group, GROUPS, GROUP_COUNT);
    if (gi < 0) {
        return 0;
    }
    const char *base = (strcmp(tense, "fut") == 0) ? verb->inf : verb->stem;
    strcpy(out, base);
    strcat(out, ENDINGS[gi][ti][pi]);
    return 1;
}

int difficulty(const Verb *verb, const char *tense, const char *person) {
    char form[MAX_FORM];
    if (!conjugate(verb, tense, person, form)) {
        return -1;
    }
    int ti = find_index(tense, TENSES, TENSE_COUNT);
    int pi = find_index(person, PERSONS, PERSON_COUNT);
    int gi = find_index(verb->group, GROUPS, GROUP_COUNT);
    int score = 10 * (int)strlen(form) + 3 * prefix_overlap(form, verb->inf);
    score += GROUP_WEIGHT[gi] + 5 * (ti + 1);
    if (verb->ovr[ti * PERSON_COUNT + pi][0] != '\0') {
        score += 7;
    }
    return score;
}

static int row_less(const RankRow *a, const RankRow *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    int cmp = strcmp(a->form, b->form);
    if (cmp != 0) {
        return cmp < 0;
    }
    return strcmp(a->vid, b->vid) < 0;
}

int rank_verbs(const Store *store, const char *tense, const char *person,
               int k, RankRow *rows) {
    int order[MAX_VERBS];
    int n = store_order(store, order);
    int m = 0;
    for (int i = 0; i < n && m < MAX_ROWS; i += 1) {
        const Verb *verb = &store->items[order[i]];
        char form[MAX_FORM];
        if (!conjugate(verb, tense, person, form)) {
            continue;
        }
        strcpy(rows[m].vid, verb->vid);
        rows[m].score = difficulty(verb, tense, person);
        strcpy(rows[m].form, form);
        m += 1;
    }
    for (int i = 0; i < m; i += 1) {
        int best = i;
        for (int j = i + 1; j < m; j += 1) {
            if (row_less(&rows[j], &rows[best])) {
                best = j;
            }
        }
        if (best != i) {
            RankRow hold = rows[i];
            rows[i] = rows[best];
            rows[best] = hold;
        }
    }
    if (k < m) {
        m = k;
    }
    return m;
}
