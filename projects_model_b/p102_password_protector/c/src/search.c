#include "common.h"

typedef struct {
    const char *ident;
    const char *service;
    char status[16];
    bool has_ident;
    bool has_service;
    bool has_status;
    int64_t low;
    int64_t high;
} FilterArgs;

static int cmp_by_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    return strcmp(a->ident, b->ident);
}

static int cmp_leaderboard(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->age != b->age) {
        return a->age < b->age ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static bool decode_filter(const LexParsed *parsed, FilterArgs *args) {
    const char *optional[] = {"id", "service", "status", "min", "max"};
    const char *value;
    int index;
    memset(args, 0, sizeof(*args));
    args->high = 10000;
    if (!lex_require_keys(parsed, NULL, 0, optional, 5)) {
        return false;
    }
    value = lex_get(parsed, "id");
    if (value != NULL) {
        if (!dom_valid_label(value, 32)) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        args->ident = value;
        args->has_ident = true;
    }
    value = lex_get(parsed, "service");
    if (value != NULL) {
        if (!dom_valid_label(value, 24)) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        args->service = value;
        args->has_service = true;
    }
    value = lex_get(parsed, "status");
    if (value != NULL) {
        if (strlen(value) >= sizeof(args->status)) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        for (index = 0; value[index] != '\0'; ++index) {
            args->status[index] = (char)toupper((unsigned char)value[index]);
        }
        args->status[index] = '\0';
        if (strcmp(args->status, STATUS_WEAK) != 0 &&
            strcmp(args->status, STATUS_FAIR) != 0 &&
            strcmp(args->status, STATUS_STRONG) != 0 &&
            strcmp(args->status, STATUS_EXPIRED) != 0) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        args->has_status = true;
    }
    if (lex_get(parsed, "min") != NULL &&
        !lex_int_field(parsed, "min", 0, 10000, &args->low)) {
        return false;
    }
    if (lex_get(parsed, "max") != NULL &&
        !lex_int_field(parsed, "max", 0, 10000, &args->high)) {
        return false;
    }
    if (args->low > args->high) {
        err_set(ST_RANGE, "RANGE");
        return false;
    }
    return true;
}

bool srch_filter(Registry *registry, const LexParsed *parsed) {
    FilterArgs args;
    Record *rows;
    int64_t count = 0;
    int64_t kept = 0;
    int64_t index;
    char buffer[192];
    if (!decode_filter(parsed, &args)) {
        return false;
    }
    rows = reg_active_rows(registry, &count);
    if (!err_ok()) {
        return false;
    }
    for (index = 0; index < count; ++index) {
        Record *row = &rows[index];
        bool keep = true;
        if (args.has_ident && strcmp(row->ident, args.ident) != 0) {
            keep = false;
        }
        if (args.has_service && strcmp(row->service, args.service) != 0) {
            keep = false;
        }
        if (args.has_status && strcmp(row->status, args.status) != 0) {
            keep = false;
        }
        if (row->score < args.low || row->score > args.high) {
            keep = false;
        }
        if (keep) {
            rows[kept] = *row;
            kept += 1;
        }
    }
    qsort(rows, (size_t)kept, sizeof(Record), cmp_by_id);
    printf("COUNT %" PRId64 "\n", kept);
    for (index = 0; index < kept; ++index) {
        met_format_record(&rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    free(rows);
    return true;
}

bool srch_leaderboard(Registry *registry, const LexParsed *parsed) {
    const char *optional[] = {"k", "min", "status"};
    Record *rows;
    int64_t count = 0;
    int64_t kept = 0;
    int64_t index;
    int64_t k = 5;
    int64_t low = 0;
    char status[16];
    bool has_status = false;
    const char *value;
    char buffer[192];
    if (!lex_require_keys(parsed, NULL, 0, optional, 3)) {
        return false;
    }
    if (lex_get(parsed, "k") != NULL &&
        !lex_int_field(parsed, "k", 1, 100, &k)) {
        return false;
    }
    if (lex_get(parsed, "min") != NULL &&
        !lex_int_field(parsed, "min", 0, 10000, &low)) {
        return false;
    }
    value = lex_get(parsed, "status");
    if (value != NULL) {
        int index_char;
        if (strlen(value) >= sizeof(status)) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        for (index_char = 0; value[index_char] != '\0'; ++index_char) {
            status[index_char] = (char)toupper((unsigned char)value[index_char]);
        }
        status[index_char] = '\0';
        if (strcmp(status, STATUS_WEAK) != 0 &&
            strcmp(status, STATUS_FAIR) != 0 &&
            strcmp(status, STATUS_STRONG) != 0 &&
            strcmp(status, STATUS_EXPIRED) != 0) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        has_status = true;
    }
    rows = reg_active_rows(registry, &count);
    if (!err_ok()) {
        return false;
    }
    for (index = 0; index < count; ++index) {
        if (rows[index].score < low) {
            continue;
        }
        if (has_status && strcmp(rows[index].status, status) != 0) {
            continue;
        }
        rows[kept] = rows[index];
        kept += 1;
    }
    qsort(rows, (size_t)kept, sizeof(Record), cmp_leaderboard);
    if (kept > k) {
        kept = k;
    }
    printf("TOP %" PRId64 "\n", kept);
    for (index = 0; index < kept; ++index) {
        met_format_rank(index + 1, &rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    free(rows);
    return true;
}
