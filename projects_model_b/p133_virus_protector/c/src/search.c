#include "common.h"

static int compare_leader(const void *left, const void *right) {
    const Threat *a = (const Threat *)left;
    const Threat *b = (const Threat *)right;
    if (a->risk != b->risk) return a->risk > b->risk ? -1 : 1;
    if (a->threats != b->threats) return a->threats > b->threats ? -1 : 1;
    return strcmp(a->id, b->id);
}

static void upper_copy(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

StatusCode srch_filter(Registry *reg, char tokens[][MAX_TOKEN], int count,
                       Threat *rows, int *row_count) {
    if (count < 2) return ST_BAD_ARG;
    char mode[16];
    upper_copy(tokens[1], mode, sizeof(mode));
    int total = reg_sorted(reg, rows);
    int selected = 0;
    if (strcmp(mode, "STATUS") == 0) {
        if (count != 3) return ST_BAD_ARG;
        char wanted[16];
        upper_copy(tokens[2], wanted, sizeof(wanted));
        if (strcmp(wanted, "ACTIVE") != 0 &&
            strcmp(wanted, "QUARANTINED") != 0) {
            return ST_BAD_ARG;
        }
        for (int index = 0; index < total; ++index) {
            if (strcmp(dom_status(&rows[index]), wanted) == 0) {
                rows[selected++] = rows[index];
            }
        }
    } else if (strcmp(mode, "ZONE") == 0) {
        if (count != 3 || !valid_zone(tokens[2])) return ST_BAD_ARG;
        for (int index = 0; index < total; ++index) {
            if (strcmp(rows[index].zone, tokens[2]) == 0) {
                rows[selected++] = rows[index];
            }
        }
    } else if (strcmp(mode, "RISK") == 0) {
        if (count != 4) return ST_BAD_ARG;
        int64_t low = 0;
        int64_t high = 0;
        if (!parse_i64(tokens[2], 0, 10000, &low) ||
            !parse_i64(tokens[3], 0, 10000, &high) || low > high) {
            return ST_BAD_ARG;
        }
        for (int index = 0; index < total; ++index) {
            if (low <= rows[index].risk && rows[index].risk <= high) {
                rows[selected++] = rows[index];
            }
        }
    } else {
        return ST_BAD_ARG;
    }
    *row_count = selected;
    return ST_OK;
}

int srch_topk(Registry *reg, int wanted, Threat *rows) {
    int total = reg_sorted(reg, rows);
    qsort(rows, (size_t)total, sizeof(Threat), compare_leader);
    if (wanted < total) total = wanted;
    return total;
}
