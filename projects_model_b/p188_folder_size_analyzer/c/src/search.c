#include "common.h"

int srch_compare(const void *left, const void *right) {
    const Folder *a = (const Folder *)left;
    const Folder *b = (const Folder *)right;
    if (a->size != b->size) {
        return a->size > b->size ? -1 : 1;
    }
    if (a->files != b->files) {
        return a->files > b->files ? -1 : 1;
    }
    return strcmp(a->fid, b->fid);
}

int64_t srch_share_bp(int64_t size, int64_t total) {
    int64_t whole;
    int64_t remainder;
    int64_t share;
    int64_t place = 1000;
    int step;
    if (total == 0) {
        return 0;
    }
    whole = size / total;
    remainder = size - whole * total;
    share = whole * 10000;
    for (step = 0; step < 4; ++step) {
        int64_t digit;
        remainder *= 10;
        digit = remainder / total;
        share += digit * place;
        remainder -= digit * total;
        place /= 10;
    }
    return share;
}

int srch_filter(const Registry *registry, const LineScan *scan,
                Folder *rows, int limit, StatusCode *status) {
    static const char *const optional[] = {"parent", "min", "max"};
    const char *parent = NULL;
    const char *lo_text;
    const char *hi_text;
    int64_t lo = 0;
    int64_t hi = 0;
    int count;
    int kept = 0;
    int i;
    *status = lex_require_keys(scan, NULL, 0, optional, 3);
    if (*status != ST_OK) {
        return 0;
    }
    if (lex_arg(scan, "parent") != NULL) {
        parent = lex_arg(scan, "parent")->value;
        if (strcmp(parent, "ROOT") != 0 && !lex_valid_id(parent)) {
            *status = ST_BAD_ARG;
            return 0;
        }
    }
    lo_text = lex_arg_or(scan, "min", "0");
    hi_text = lex_arg_or(scan, "max", "1000000000000");
    if (!lex_decode_int(lo_text, 1000000000000LL, &lo) ||
        !lex_decode_int(hi_text, 1000000000000LL, &hi) || lo > hi) {
        *status = ST_BAD_ARG;
        return 0;
    }
    count = reg_entries(registry, parent, rows, limit);
    for (i = 0; i < count; ++i) {
        if (rows[i].size >= lo && rows[i].size <= hi) {
            rows[kept] = rows[i];
            kept += 1;
        }
    }
    qsort(rows, (size_t)kept, sizeof(Folder), srch_compare);
    *status = ST_OK;
    return kept;
}

int srch_leaderboard(const Registry *registry, const LineScan *scan,
                     Ranked *ranked, int limit, int64_t *k, StatusCode *status) {
    static const char *const optional[] = {"k"};
    Folder rows[MAX_FOLDERS];
    int64_t total;
    int64_t take;
    int count;
    int i;
    *status = lex_require_keys(scan, NULL, 0, optional, 1);
    if (*status != ST_OK) {
        return 0;
    }
    if (!lex_decode_int(lex_arg_or(scan, "k", "10"), 256, k) || *k < 1) {
        *status = ST_BAD_ARG;
        return 0;
    }
    total = reg_total_bytes(registry);
    count = reg_entries(registry, NULL, rows, MAX_FOLDERS);
    qsort(rows, (size_t)count, sizeof(Folder), srch_compare);
    take = *k < (int64_t)count ? *k : (int64_t)count;
    if (take > (int64_t)limit) {
        take = (int64_t)limit;
    }
    for (i = 0; i < (int)take; ++i) {
        ranked[i].rank = (int64_t)i + 1;
        ranked[i].folder = rows[i];
        ranked[i].share = srch_share_bp(rows[i].size, total);
    }
    *status = ST_OK;
    return (int)take;
}
