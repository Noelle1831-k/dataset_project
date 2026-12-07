#include "common.h"

enum SortMode { MODE_SCORE = 0, MODE_GOLD, MODE_HP, MODE_NAME, MODE_ID };

static int mode_of(const char *token) {
    if (strcmp(token, "GOLD") == 0) {
        return MODE_GOLD;
    }
    if (strcmp(token, "HP") == 0) {
        return MODE_HP;
    }
    if (strcmp(token, "NAME") == 0) {
        return MODE_NAME;
    }
    if (strcmp(token, "ID") == 0) {
        return MODE_ID;
    }
    return MODE_SCORE;
}

static bool known_sort(const char *token) {
    return strcmp(token, "SCORE") == 0 || strcmp(token, "GOLD") == 0
        || strcmp(token, "HP") == 0 || strcmp(token, "NAME") == 0
        || strcmp(token, "ID") == 0;
}

static bool hero_less(const Hero *a, const Hero *b, int mode) {
    if (mode == MODE_NAME) {
        if (strcmp(a->name, b->name) != 0) {
            return strcmp(a->name, b->name) < 0;
        }
    } else if (mode == MODE_GOLD) {
        if (a->gold != b->gold) {
            return a->gold > b->gold;
        }
    } else if (mode == MODE_HP) {
        if (a->hp != b->hp) {
            return a->hp > b->hp;
        }
    } else if (mode == MODE_ID) {
        return a->hid < b->hid;
    } else if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->gold != b->gold) {
        return a->gold > b->gold;
    }
    return a->hid < b->hid;
}

static void sort_rows(Hero **rows, int n, int mode) {
    for (int i = 1; i < n; ++i) {
        Hero *key = rows[i];
        int j = i - 1;
        while (j >= 0 && hero_less(key, rows[j], mode)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

static int top_k(Registry *reg, int64_t k, Hero **rows) {
    int n = 0;
    for (int i = 0; i < reg->n; ++i) {
        rows[n++] = &reg->heroes[i];
    }
    sort_rows(rows, n, MODE_SCORE);
    if (k < (int64_t)n) {
        n = (int)k;
    }
    return n;
}

void srch_filter(Registry *reg, const Pair *pairs, int np, Outcome *out) {
    memset(out, 0, sizeof(*out));
    char klass[10];
    bool has_class = false;
    const char *raw_class = lex_lookup(pairs, np, "class");
    if (raw_class != NULL) {
        if (lex_enum(raw_class, klass, sizeof(klass)) != ST_OK || !dom_is_class(klass)) {
            out->status = ST_BAD_ARG;
            snprintf(out->lines[0], OUT_LINE_LEN, "ERR ARG");
            out->n = 1;
            return;
        }
        has_class = true;
    }
    int64_t min_gold = 0;
    const char *raw_gold = lex_lookup(pairs, np, "min_gold");
    if (raw_gold != NULL) {
        if (lex_int(raw_gold, &min_gold) != ST_OK
            || !lex_in_range(min_gold, 0, 1000000)) {
            out->status = ST_BAD_ARG;
            snprintf(out->lines[0], OUT_LINE_LEN, "ERR ARG");
            out->n = 1;
            return;
        }
    }
    int64_t limit = DOM_MAX_HEROES;
    const char *raw_limit = lex_lookup(pairs, np, "limit");
    if (raw_limit != NULL) {
        if (lex_int(raw_limit, &limit) != ST_OK || !lex_in_range(limit, 1, DOM_MAX_HEROES)) {
            out->status = ST_BAD_ARG;
            snprintf(out->lines[0], OUT_LINE_LEN, "ERR ARG");
            out->n = 1;
            return;
        }
    }
    int mode = MODE_SCORE;
    const char *raw_sort = lex_lookup(pairs, np, "sort");
    if (raw_sort != NULL) {
        char token[10];
        if (lex_enum(raw_sort, token, sizeof(token)) != ST_OK || !known_sort(token)) {
            out->status = ST_BAD_ARG;
            snprintf(out->lines[0], OUT_LINE_LEN, "ERR ARG");
            out->n = 1;
            return;
        }
        mode = mode_of(token);
    }
    Hero *rows[DOM_MAX_HEROES];
    int matched = 0;
    for (int i = 0; i < reg->n; ++i) {
        Hero *hero = &reg->heroes[i];
        if (has_class && strcmp(hero->klass, klass) != 0) {
            continue;
        }
        if (hero->gold < min_gold) {
            continue;
        }
        rows[matched++] = hero;
    }
    sort_rows(rows, matched, mode);
    int shown = matched;
    if (limit < (int64_t)shown) {
        shown = (int)limit;
    }
    snprintf(out->lines[out->n], OUT_LINE_LEN,
             "OK REPORT mode=filter matched=%d shown=%d", matched, shown);
    out->n += 1;
    for (int i = 0; i < shown; ++i) {
        dom_match_line(rows[i], out->lines[out->n], OUT_LINE_LEN);
        out->n += 1;
    }
    out->status = ST_OK;
}

void srch_board(Registry *reg, const Pair *pairs, int np, Outcome *out) {
    memset(out, 0, sizeof(*out));
    int64_t k = 3;
    const char *raw_k = lex_lookup(pairs, np, "k");
    if (raw_k != NULL) {
        if (lex_int(raw_k, &k) != ST_OK || !lex_in_range(k, 1, DOM_MAX_HEROES)) {
            out->status = ST_BAD_ARG;
            snprintf(out->lines[0], OUT_LINE_LEN, "ERR ARG");
            out->n = 1;
            return;
        }
    }
    Hero *rows[DOM_MAX_HEROES];
    int n = top_k(reg, k, rows);
    snprintf(out->lines[out->n], OUT_LINE_LEN,
             "OK REPORT mode=board k=%" PRId64 " total=%d", k, reg->n);
    out->n += 1;
    for (int i = 0; i < n; ++i) {
        snprintf(out->lines[out->n], OUT_LINE_LEN,
                 "RANK %d id=%" PRId64 " name=%s score=%" PRId64,
                 i + 1, rows[i]->hid, rows[i]->name, rows[i]->score);
        out->n += 1;
    }
    out->status = ST_OK;
}
