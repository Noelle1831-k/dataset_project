#include "common.h"

bool srch_passes(const Record *row, int64_t minimum, int64_t maximum)
{
    return row->score >= minimum && row->score <= maximum;
}

static int cmp_records(const void *left, const void *right)
{
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->ticks != b->ticks) {
        return a->ticks < b->ticks ? -1 : 1;
    }
    int id_cmp = strcmp(a->id, b->id);
    if (id_cmp != 0) {
        return id_cmp;
    }
    if (a->run != b->run) {
        return a->run < b->run ? -1 : 1;
    }
    return 0;
}

int srch_filter_rank(const Record *records, int count, int top,
                     int64_t minimum, int64_t maximum, Record *out)
{
    int used = 0;
    for (int i = 0; i < count; i += 1) {
        if (srch_passes(&records[i], minimum, maximum)) {
            out[used] = records[i];
            used += 1;
        }
    }
    qsort(out, (size_t)used, sizeof(Record), cmp_records);
    if (used > top) {
        used = top;
    }
    return used;
}

static int cmp_ids(const void *left, const void *right)
{
    return strcmp((const char *)left, (const char *)right);
}

int srch_scan_levels(const Level *levels, int count, int minimum_stars,
                     char *ids, int cap)
{
    int used = 0;
    char local[REG_MAX_LEVELS][17];
    for (int i = 0; i < count && used < cap; i += 1) {
        if (dom_star_count(&levels[i]) >= minimum_stars) {
            strncpy(local[used], levels[i].id, 16);
            local[used][16] = '\0';
            used += 1;
        }
    }
    qsort(local, (size_t)used, sizeof(local[0]), cmp_ids);
    for (int i = 0; i < used; i += 1) {
        strncpy(ids + i * 17, local[i], 16);
        ids[i * 17 + 16] = '\0';
    }
    return used;
}
