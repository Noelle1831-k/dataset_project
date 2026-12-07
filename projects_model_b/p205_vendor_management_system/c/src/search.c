#include "common.h"

static const char *srch_sort_key = "id";
static int srch_sort_dir = 1;

static bool srch_numeric_field(const char *field) {
    return strcmp(field, "tier") == 0 || strcmp(field, "spend") == 0
        || strcmp(field, "risk") == 0 || strcmp(field, "perf") == 0;
}

static bool srch_text_field(const char *field) {
    return strcmp(field, "id") == 0 || strcmp(field, "name") == 0
        || strcmp(field, "category") == 0;
}

static bool srch_is_operator(const char *op) {
    return strcmp(op, "=") == 0 || strcmp(op, "==") == 0 || strcmp(op, "!=") == 0
        || strcmp(op, "<") == 0 || strcmp(op, "<=") == 0 || strcmp(op, ">") == 0
        || strcmp(op, ">=") == 0;
}

static bool srch_is_sort_key(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "name") == 0 || strcmp(key, "tier") == 0
        || strcmp(key, "category") == 0 || strcmp(key, "spend") == 0
        || strcmp(key, "perf") == 0 || strcmp(key, "risk") == 0
        || strcmp(key, "status") == 0;
}

static const char *srch_text_value(const Vendor *vendor, const char *key) {
    if (strcmp(key, "id") == 0) {
        return vendor->vid;
    }
    if (strcmp(key, "name") == 0) {
        return vendor->name;
    }
    if (strcmp(key, "category") == 0) {
        return vendor->category;
    }
    return vendor->status;
}

static int64_t srch_numeric_value(const Vendor *vendor, const char *key) {
    if (strcmp(key, "tier") == 0) {
        return (int64_t)vendor->tier;
    }
    if (strcmp(key, "spend") == 0) {
        return vendor->spend;
    }
    if (strcmp(key, "perf") == 0) {
        return dom_perf(vendor);
    }
    if (strcmp(key, "risk") == 0) {
        return dom_risk(vendor);
    }
    return (int64_t)dom_status_index(vendor->status);
}

int srch_compare(const Vendor *left, const Vendor *right, const char *key) {
    if (srch_text_field(key)) {
        int cmp = strcmp(srch_text_value(left, key), srch_text_value(right, key));
        if (cmp < 0) {
            return -1;
        }
        if (cmp > 0) {
            return 1;
        }
        return 0;
    }
    {
        int64_t a = srch_numeric_value(left, key);
        int64_t b = srch_numeric_value(right, key);
        if (a < b) {
            return -1;
        }
        if (a > b) {
            return 1;
        }
        return 0;
    }
}

static bool srch_passes(const Vendor *vendor, const char *field, const char *op,
                        const char *target_text, int64_t target_number) {
    if (srch_text_field(field) || strcmp(field, "status") == 0) {
        const char *actual = srch_text_value(vendor, field);
        if (strcmp(op, "=") == 0 || strcmp(op, "==") == 0) {
            return strcmp(actual, target_text) == 0;
        }
        if (strcmp(op, "!=") == 0) {
            return strcmp(actual, target_text) != 0;
        }
        return false;
    }
    {
        int64_t actual = srch_numeric_value(vendor, field);
        if (strcmp(op, "=") == 0 || strcmp(op, "==") == 0) {
            return actual == target_number;
        }
        if (strcmp(op, "!=") == 0) {
            return actual != target_number;
        }
        if (strcmp(op, "<") == 0) {
            return actual < target_number;
        }
        if (strcmp(op, "<=") == 0) {
            return actual <= target_number;
        }
        if (strcmp(op, ">") == 0) {
            return actual > target_number;
        }
        if (strcmp(op, ">=") == 0) {
            return actual >= target_number;
        }
        return false;
    }
}

static int srch_cmp_rows(const void *a, const void *b) {
    Vendor *left = *(Vendor **)a;
    Vendor *right = *(Vendor **)b;
    int cmp = srch_compare(left, right, srch_sort_key);
    if (srch_sort_dir < 0) {
        cmp = -cmp;
    }
    if (cmp != 0) {
        return cmp;
    }
    return strcmp(left->vid, right->vid);
}

static void srch_render(const Vendor *vendor) {
    printf("V id=%s name=%s tier=%d category=%s spend=%" PRId64 " perf=%" PRId64
           " risk=%" PRId64 " status=%s\n",
           vendor->vid, vendor->name, vendor->tier, vendor->category, vendor->spend,
           dom_perf(vendor), dom_risk(vendor), vendor->status);
}

void srch_filter(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const options[] = {"sort", "dir", "limit"};
    const char *field;
    const char *op;
    const char *raw;
    const char *target_text;
    const char *sort_key;
    const char *direction;
    const char *bad;
    char direction_buf[16];
    int64_t target_number = 0;
    int64_t limit_value = 500;
    int limit;
    int total;
    int matched = 0;
    int kept;
    int index;
    Vendor **rows;
    (void)jrn;
    if (tok->pos_count != 3) {
        ops_fail("SYNTAX", "filter needs field op value");
        return;
    }
    field = tok->pos[0];
    op = tok->pos[1];
    raw = tok->pos[2];
    if (!srch_numeric_field(field) && !srch_text_field(field) && strcmp(field, "status") != 0) {
        ops_failf("ARG", "unknown filter field %s", field);
        return;
    }
    if (!srch_is_operator(op)) {
        ops_failf("ARG", "unknown operator %s", op);
        return;
    }
    for (index = 0; index < tok->kv_count; index += 1) {
        bool known = false;
        int inner;
        for (inner = 0; inner < 3; inner += 1) {
            if (strcmp(tok->kv[index].key, options[inner]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            ops_failf("ARG", "unknown option %s", tok->kv[index].key);
            return;
        }
    }
    target_text = raw;
    if (srch_numeric_field(field)) {
        int64_t low = 0;
        int64_t high = 100;
        if (strcmp(field, "tier") == 0) {
            low = 1;
            high = 4;
        } else if (strcmp(field, "spend") == 0) {
            high = 10000000;
        }
        if (!lex_decode_int(raw, low, high, &target_number)) {
            ops_fail("RANGE", "bad filter value");
            return;
        }
    } else if (strcmp(field, "status") == 0) {
        if (!dom_valid_status(raw)) {
            ops_failf("ARG", "unknown status %s", raw);
            return;
        }
    } else if (strcmp(field, "name") == 0) {
        if (!lex_valid_cell(raw, DOM_MAX_NAME)) {
            ops_fail("ARG", "invalid name");
            return;
        }
    } else if (strcmp(field, "category") == 0) {
        if (!lex_valid_cell(raw, DOM_MAX_CATEGORY)) {
            ops_fail("ARG", "invalid category");
            return;
        }
    } else if (!lex_valid_ident(raw, 20)) {
        ops_fail("ARG", "invalid id");
        return;
    }
    sort_key = tok_kv(tok, "sort");
    if (sort_key == NULL) {
        sort_key = "id";
    }
    if (!srch_is_sort_key(sort_key)) {
        ops_failf("ARG", "unknown sort key %s", sort_key);
        return;
    }
    direction = tok_kv(tok, "dir");
    if (direction == NULL) {
        direction = "asc";
    }
    if (strlen(direction) >= sizeof(direction_buf)) {
        ops_fail("ARG", "bad direction");
        return;
    }
    for (index = 0; direction[index] != '\0'; index += 1) {
        direction_buf[index] = (char)tolower((unsigned char)direction[index]);
    }
    direction_buf[index] = '\0';
    if (strcmp(direction_buf, "asc") != 0 && strcmp(direction_buf, "desc") != 0) {
        ops_failf("ARG", "bad direction %s", direction_buf);
        return;
    }
    bad = tok_kv(tok, "limit");
    if (bad != NULL) {
        if (!lex_decode_int(bad, 1, 500, &limit_value)) {
            ops_fail("RANGE", "limit out of range");
            return;
        }
    }
    limit = (int)limit_value;
    total = reg_count(reg);
    rows = total > 0 ? (Vendor **)malloc(sizeof(Vendor *) * (size_t)total) : NULL;
    if (rows == NULL) {
        printf("OK FILTER count=0 matched=0\n");
        return;
    }
    total = reg_ordered(reg, rows, total);
    matched = 0;
    for (index = 0; index < total; index += 1) {
        if (srch_passes(rows[index], field, op, target_text, target_number)) {
            rows[matched] = rows[index];
            matched += 1;
        }
    }
    srch_sort_key = sort_key;
    srch_sort_dir = strcmp(direction_buf, "desc") == 0 ? -1 : 1;
    qsort(rows, (size_t)matched, sizeof(Vendor *), srch_cmp_rows);
    kept = matched > limit ? limit : matched;
    printf("OK FILTER count=%d matched=%d\n", kept, matched);
    for (index = 0; index < kept; index += 1) {
        srch_render(rows[index]);
    }
    free(rows);
}
