#include "common.h"

static int sort_mode = 0;

static int cmp_entries(const void *left, const void *right) {
    const Entry *a = *(const Entry * const *)left;
    const Entry *b = *(const Entry * const *)right;
    if (sort_mode == 1 && a->strength != b->strength) {
        return a->strength > b->strength ? -1 : 1;
    }
    if (sort_mode == 2 && strcmp(a->service, b->service) != 0) {
        return strcmp(a->service, b->service);
    }
    return strcmp(a->ident, b->ident);
}

static void sort_matches(const Entry **matches, int count, const char *order) {
    if (strcmp(order, "strength") == 0) sort_mode = 1;
    else if (strcmp(order, "service") == 0) sort_mode = 2;
    else sort_mode = 0;
    qsort(matches, (size_t)count, sizeof(matches[0]), cmp_entries);
}

static void line_entry(Lines *out, const Entry *entry) {
    if (out->count >= MAX_LINES) return;
    snprintf(out->text[out->count], LINE_CAP,
             "ENTRY id=%s vault=%s service=%s strength=%" PRId64
             " grade=%s version=%" PRId64,
             entry->ident, entry->vault, entry->service, entry->strength,
             entry->grade, entry->version);
    out->count += 1;
}

int srch_render_filter(const Registry *reg, const char *vault, int64_t minimum,
                       const char *grade, const char *order, int64_t limit, Lines *out) {
    const Entry *matches[REG_CAP];
    int count = 0;
    out->count = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Entry *entry = &reg->entries[i];
        if (vault && *vault && strcmp(entry->vault, vault) != 0) continue;
        if (entry->strength < minimum) continue;
        if (grade && *grade && strcmp(entry->grade, grade) != 0) continue;
        matches[count++] = entry;
    }
    sort_matches(matches, count, order);
    int shown = count;
    if ((int64_t)shown > limit) shown = (int)limit;
    for (int i = 0; i < shown; ++i) line_entry(out, matches[i]);
    if (out->count < MAX_LINES) {
        snprintf(out->text[out->count], LINE_CAP, "COUNT %d", shown);
        out->count += 1;
    }
    return shown;
}

int srch_top_entries(const Registry *reg, int64_t count, const Entry **out, int capacity) {
    const Entry *matches[REG_CAP];
    int total = 0;
    for (int i = 0; i < reg->count; ++i) matches[total++] = &reg->entries[i];
    sort_matches(matches, total, "strength");
    int limit = total;
    if ((int64_t)limit > count) limit = (int)count;
    if (limit > capacity) limit = capacity;
    for (int i = 0; i < limit; ++i) out[i] = matches[i];
    return limit;
}
