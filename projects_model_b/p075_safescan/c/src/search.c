#include "common.h"

static const char *const SRCH_MODES[5] = {"status", "minrisk", "maxrisk", "minsize", "path"};
static const char *const SRCH_STATUSES[4] = {"CLEAN", "SUSPECT", "INFECTED", "QUARANTINED"};

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const DomRecord *left = (const DomRecord *)left_ptr;
    const DomRecord *right = (const DomRecord *)right_ptr;
    if (left->risk != right->risk) {
        return left->risk > right->risk ? -1 : 1;
    }
    if (left->size_kb != right->size_kb) {
        return left->size_kb > right->size_kb ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static bool srch_matches(const DomRecord *rec, const char *mode,
                         int64_t number, const char *text) {
    if (strcmp(mode, "status") == 0) {
        return strcmp(dom_status(rec), text) == 0;
    }
    if (strcmp(mode, "minrisk") == 0) {
        return rec->risk >= number;
    }
    if (strcmp(mode, "maxrisk") == 0) {
        return rec->risk <= number;
    }
    if (strcmp(mode, "minsize") == 0) {
        return rec->size_kb >= number;
    }
    return strstr(rec->path, text) != NULL;
}

bool srch_filter_mode(const char *mode) {
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(mode, SRCH_MODES[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool srch_decode(const char *mode, const char *token, int64_t *number, char *text) {
    if (strcmp(mode, "status") == 0) {
        for (int index = 0; index < 4; index += 1) {
            if (strcmp(token, SRCH_STATUSES[index]) == 0) {
                strcpy(text, token);
                return true;
            }
        }
        return false;
    }
    if (strcmp(mode, "minrisk") == 0 || strcmp(mode, "maxrisk") == 0) {
        return lex_uint(token, 0, SC_MAX_RISK, number);
    }
    if (strcmp(mode, "minsize") == 0) {
        return lex_uint(token, 1, SC_MAX_SIZE, number);
    }
    size_t length = strlen(token);
    if (length < 1 || length > SC_PATH_MAX) {
        return false;
    }
    strcpy(text, token);
    return true;
}

int srch_filter(const Registry *reg, const char *mode, int64_t number, const char *text) {
    DomRecord ordered[SC_MAX_FILES];
    memcpy(ordered, reg->rows, sizeof(DomRecord) * (size_t)reg->count);
    qsort(ordered, (size_t)reg->count, sizeof(DomRecord), srch_compare);
    int printed = 0;
    for (int index = 0; index < reg->count; index += 1) {
        const DomRecord *rec = &ordered[index];
        if (!srch_matches(rec, mode, number, text)) {
            continue;
        }
        printf("%s %s %" PRId64 " %" PRId64 " %s\n",
               rec->id, dom_status(rec), rec->risk, rec->size_kb, rec->path);
        printed += 1;
    }
    return printed;
}

int srch_leaderboard(const Registry *reg, int64_t top_k) {
    DomRecord ordered[SC_MAX_FILES];
    memcpy(ordered, reg->rows, sizeof(DomRecord) * (size_t)reg->count);
    qsort(ordered, (size_t)reg->count, sizeof(DomRecord), srch_compare);
    int limit = reg->count;
    if (top_k < (int64_t)limit) {
        limit = (int)top_k;
    }
    for (int index = 0; index < limit; index += 1) {
        const DomRecord *rec = &ordered[index];
        printf("%d %s %" PRId64 " %s\n",
               index + 1, rec->id, rec->risk, dom_status(rec));
    }
    return limit;
}
