#include "common.h"

#include <stdlib.h>

static int compare_i64(const void *left_raw, const void *right_raw) {
    const int64_t left = *(const int64_t *)left_raw;
    const int64_t right = *(const int64_t *)right_raw;
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

static int64_t median_values(int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(values[0]), compare_i64);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t percentile90(int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(values[0]), compare_i64);
    const int64_t n = (int64_t)count;
    const int64_t index = ((90 * n + 99) / 100) - 1;
    return values[(size_t)index];
}

void met_print_row(const Module *module) {
    printf("ROW id=%s lang=%s loc=%" PRId64 " comments=%" PRId64
           " blanks=%" PRId64 " deps=%" PRId64 " total=%" PRId64
           " density=%" PRId64 "\n",
           module->id, module->lang, module->loc, module->comments,
           module->blanks, module->deps, dom_total(module),
           dom_density(module));
}

void met_print_report(const Registry *reg) {
    int64_t loc_total = 0;
    int64_t comment_total = 0;
    int64_t blank_total = 0;
    int64_t counts[4] = {0, 0, 0, 0};
    int64_t locs[MODULE_CAPACITY];
    int64_t deps[MODULE_CAPACITY];
    const size_t count = reg_count(reg);
    for (size_t index = 0; index < count; index += 1) {
        const Module *module = reg_at(reg, index);
        loc_total += module->loc;
        comment_total += module->comments;
        blank_total += module->blanks;
        counts[(size_t)dom_size(module->loc)] += 1;
        locs[index] = module->loc;
        deps[index] = module->deps;
    }
    const int64_t all_total = loc_total + comment_total + blank_total;
    const int64_t density = all_total > 0 ? (loc_total * 10000) / all_total : 0;
    printf("SUMMARY modules=%" PRId64 " loc=%" PRId64 " total=%" PRId64
           " density=%" PRId64 "\n",
           (int64_t)count, loc_total, all_total, density);
    printf("TYPES EMPTY=%" PRId64 " SMALL=%" PRId64 " MEDIUM=%" PRId64
           " LARGE=%" PRId64 "\n",
           counts[0], counts[1], counts[2], counts[3]);
    printf("MEDIAN loc=%" PRId64 " deps=%" PRId64 "\n",
           median_values(locs, count), median_values(deps, count));
    printf("P90 loc=%" PRId64 " deps=%" PRId64 "\n",
           percentile90(locs, count), percentile90(deps, count));
    if (count == 0) {
        printf("TOP none\n");
        return;
    }
    const Module *top = reg_at(reg, 0);
    for (size_t index = 1; index < count; index += 1) {
        const Module *module = reg_at(reg, index);
        if (module->loc > top->loc ||
            (module->loc == top->loc && strcmp(module->id, top->id) < 0)) {
            top = module;
        }
    }
    printf("TOP id=%s loc=%" PRId64 " total=%" PRId64 "\n",
           top->id, top->loc, dom_total(top));
}
