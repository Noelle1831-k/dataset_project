#include "common.h"

typedef struct {
    bool has_kind;
    char kind[MAX_KIND];
    int64_t min_orbit;
    int64_t max_orbit;
    int64_t min_hazard;
    int sort_key;
    int desc;
    int64_t limit;
} FilterSpec;

static int64_t srch_primary(const Body *body, int key) {
    if (key == 1) {
        return body->orbit;
    }
    if (key == 2) {
        return body->mass;
    }
    return body->hazard;
}

static int srch_order(const Body *left, const Body *right, int key, int desc) {
    if (key == 0) {
        int cmp = strcmp(left->id, right->id);
        return desc ? -cmp : cmp;
    }
    int64_t a = srch_primary(left, key);
    int64_t b = srch_primary(right, key);
    if (a != b) {
        if (desc) {
            return a > b ? -1 : 1;
        }
        return a < b ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static void srch_sort(Body *rows, int count, int key, int desc) {
    for (int i = 1; i < count; ++i) {
        Body carry = rows[i];
        int j = i;
        while (j > 0 && srch_order(&rows[j - 1], &carry, key, desc) > 0) {
            rows[j] = rows[j - 1];
            j -= 1;
        }
        rows[j] = carry;
    }
}

static bool srch_parse(const Tokens *tok, FilterSpec *spec, const char **err) {
    spec->has_kind = false;
    spec->min_orbit = 0;
    spec->max_orbit = 100000;
    spec->min_hazard = 0;
    spec->sort_key = 0;
    spec->desc = 0;
    spec->limit = 50;
    for (int i = 0; i < tok->argc; ++i) {
        char token[MAX_TOKEN];
        size_t marks = 0;
        memcpy(token, tok->args[i], strlen(tok->args[i]) + 1);
        for (size_t j = 0; token[j] != '\0'; ++j) {
            if (token[j] == '=') {
                marks += 1;
            }
        }
        if (marks != 1) {
            *err = "ERR SYNTAX";
            return false;
        }
        char *eq = strchr(token, '=');
        char *key = token;
        char *raw = eq + 1;
        *eq = '\0';
        if (strcmp(key, "kind") == 0) {
            spec->has_kind = true;
            if (!lex_kind(raw, spec->kind, err)) {
                return false;
            }
        } else if (strcmp(key, "sort") == 0) {
            if (strcmp(raw, "id") == 0) {
                spec->sort_key = 0;
            } else if (strcmp(raw, "orbit") == 0) {
                spec->sort_key = 1;
            } else if (strcmp(raw, "mass") == 0) {
                spec->sort_key = 2;
            } else if (strcmp(raw, "hazard") == 0) {
                spec->sort_key = 3;
            } else {
                *err = "ERR BAD_VALUE";
                return false;
            }
        } else if (strcmp(key, "desc") == 0) {
            int64_t flag = 0;
            if (!lex_flag(raw, &flag, err)) {
                return false;
            }
            spec->desc = (int)flag;
        } else if (strcmp(key, "limit") == 0) {
            if (!lex_int(raw, 0, 50, &spec->limit, err)) {
                return false;
            }
        } else if (strcmp(key, "min_orbit") == 0) {
            if (!lex_int(raw, 0, 100000, &spec->min_orbit, err)) {
                return false;
            }
        } else if (strcmp(key, "max_orbit") == 0) {
            if (!lex_int(raw, 0, 100000, &spec->max_orbit, err)) {
                return false;
            }
        } else if (strcmp(key, "min_hazard") == 0) {
            if (!lex_int(raw, 0, 100, &spec->min_hazard, err)) {
                return false;
            }
        } else {
            *err = "ERR BAD_FIELD";
            return false;
        }
    }
    if (spec->min_orbit > spec->max_orbit) {
        *err = "ERR BAD_ARG";
        return false;
    }
    return true;
}

static bool srch_matches(const Body *body, const FilterSpec *spec) {
    if (spec->has_kind && strcmp(body->kind, spec->kind) != 0) {
        return false;
    }
    if (body->orbit < spec->min_orbit || body->orbit > spec->max_orbit) {
        return false;
    }
    if (body->hazard < spec->min_hazard) {
        return false;
    }
    return true;
}

bool srch_filter(const Registry *reg, const Tokens *tok) {
    FilterSpec spec;
    const char *err = NULL;
    char buf[160];
    Body *rows = NULL;
    int matched = 0;
    int filled = 0;
    int keep = 0;
    if (!srch_parse(tok, &spec, &err)) {
        printf("%s\n", err);
        return true;
    }
    for (int i = 0; i < reg->count; ++i) {
        if (srch_matches(&reg->items[i], &spec)) {
            matched += 1;
        }
    }
    if (matched > 0) {
        rows = (Body *)malloc((size_t)matched * sizeof(Body));
        if (rows == NULL) {
            printf("ERR SYNTAX\n");
            return true;
        }
        for (int i = 0; i < reg->count; ++i) {
            if (srch_matches(&reg->items[i], &spec)) {
                rows[filled] = reg->items[i];
                filled += 1;
            }
        }
        srch_sort(rows, filled, spec.sort_key, spec.desc);
    }
    keep = (int)spec.limit;
    if (keep > filled) {
        keep = filled;
    }
    printf("FILTER %d %d\n", matched, keep);
    for (int i = 0; i < keep; ++i) {
        dom_row(&rows[i], buf, sizeof(buf));
        printf("%s\n", buf);
    }
    free(rows);
    return true;
}

static int srch_score_order(const Body *left, const Body *right) {
    int64_t a = dom_score(left);
    int64_t b = dom_score(right);
    if (a != b) {
        return a > b ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

bool srch_leaderboard(const Registry *reg, const Tokens *tok) {
    const char *err = NULL;
    int64_t top = 0;
    bool has_kind = false;
    char kind[MAX_KIND];
    int64_t rank = 1;
    if (tok->argc < 1 || tok->argc > 2) {
        printf("ERR SYNTAX\n");
        return true;
    }
    if (!lex_int(tok->args[0], 1, 25, &top, &err)) {
        printf("%s\n", err);
        return true;
    }
    if (tok->argc == 2) {
        char token[MAX_TOKEN];
        size_t marks = 0;
        memcpy(token, tok->args[1], strlen(tok->args[1]) + 1);
        for (size_t i = 0; token[i] != '\0'; ++i) {
            if (token[i] == '=') {
                marks += 1;
            }
        }
        if (marks != 1) {
            printf("ERR SYNTAX\n");
            return true;
        }
        char *eq = strchr(token, '=');
        *eq = '\0';
        if (strcmp(token, "kind") != 0) {
            printf("ERR BAD_FIELD\n");
            return true;
        }
        if (!lex_kind(eq + 1, kind, &err)) {
            printf("%s\n", err);
            return true;
        }
        has_kind = true;
    }
    int eligible = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (!has_kind || strcmp(reg->items[i].kind, kind) == 0) {
            eligible += 1;
        }
    }
    Body *rows = NULL;
    if (eligible > 0) {
        rows = (Body *)malloc((size_t)eligible * sizeof(Body));
        if (rows == NULL) {
            printf("ERR SYNTAX\n");
            return true;
        }
        int filled = 0;
        for (int i = 0; i < reg->count; ++i) {
            if (!has_kind || strcmp(reg->items[i].kind, kind) == 0) {
                rows[filled] = reg->items[i];
                filled += 1;
            }
        }
        for (int i = 1; i < filled; ++i) {
            Body carry = rows[i];
            int j = i;
            while (j > 0 && srch_score_order(&rows[j - 1], &carry) > 0) {
                rows[j] = rows[j - 1];
                j -= 1;
            }
            rows[j] = carry;
        }
    }
    int keep = (int)top;
    if (keep > eligible) {
        keep = eligible;
    }
    for (int i = 0; i < keep; ++i) {
        printf("RANK %" PRId64 " %s %" PRId64 "\n", rank, rows[i].id, dom_score(&rows[i]));
        rank += 1;
    }
    free(rows);
    return true;
}
