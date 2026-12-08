#include "common.h"

static int met_cmp_int(const void *left_ptr, const void *right_ptr)
{
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right;
}

AreaStats met_area_stats(const Image *image)
{
    AreaStats stats;
    int count = 0;
    memset(&stats, 0, sizeof(stats));
    for (int index = 0; index < image->journal_count; index++) {
        const char *kind = image->journal[index].kind;
        if (strcmp(kind, "ERASE") == 0 || strcmp(kind, "RESTORE") == 0) {
            count++;
        }
    }
    if (count == 0) {
        return stats;
    }
    int *values = (int *)malloc((size_t)count * sizeof(int));
    if (values == NULL) {
        err_set("INTERNAL");
        return stats;
    }
    int cursor = 0;
    for (int index = 0; index < image->journal_count; index++) {
        const JournalEntry *entry = &image->journal[index];
        if (strcmp(entry->kind, "ERASE") == 0 || strcmp(entry->kind, "RESTORE") == 0) {
            values[cursor++] = entry->w * entry->h;
        }
    }
    qsort(values, (size_t)count, sizeof(int), met_cmp_int);
    stats.count = count;
    for (int index = 0; index < count; index++) {
        stats.total += values[index];
    }
    stats.mean = stats.total / count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    free(values);
    return stats;
}

void met_create_line(const Image *image, char *out, size_t cap)
{
    snprintf(out, cap, "OK CREATE id=%s w=%d h=%d area=%d",
             image->id, image->width, image->height, image->area);
}

void met_erase_line(const Image *image, int added, char *out, size_t cap)
{
    snprintf(out, cap, "OK ERASE id=%s added=%d erased=%d coverage_bp=%d rev=%d",
             image->id, added, dom_erased(image), dom_coverage(image),
             image->journal_count);
}

void met_restore_line(const Image *image, int removed, char *out, size_t cap)
{
    snprintf(out, cap, "OK RESTORE id=%s removed=%d erased=%d coverage_bp=%d rev=%d",
             image->id, removed, dom_erased(image), dom_coverage(image),
             image->journal_count);
}

void met_replace_line(const Image *image, char *out, size_t cap)
{
    char color[10];
    lex_color_text(image->bg, color, sizeof(color));
    snprintf(out, cap, "OK REPLACE id=%s bg=%s state=%s coverage_bp=%d rev=%d",
             image->id, color, dom_state(image), dom_coverage(image),
             image->journal_count);
}

void met_rollback_line(const Image *image, int steps, int old_revision,
                       char *out, size_t cap)
{
    snprintf(out, cap,
             "OK ROLLBACK id=%s steps=%d rev=%d now=%d erased=%d coverage_bp=%d",
             image->id, steps, old_revision, image->journal_count,
             dom_erased(image), dom_coverage(image));
}

void met_inspect_line(const Image *image, char *out, size_t cap)
{
    char color[10];
    AreaStats stats = met_area_stats(image);
    lex_color_text(image->bg, color, sizeof(color));
    snprintf(out, cap,
             "OK INSPECT id=%s size=%dx%d bg=%s state=%s erased=%d kept=%d "
             "coverage_bp=%d rev=%d rect_ops=%d area_mean=%" PRId64
             " area_median=%" PRId64 " last=%s",
             image->id, image->width, image->height, color, dom_state(image),
             dom_erased(image), image->area - dom_erased(image),
             dom_coverage(image), image->journal_count,
             jrn_geometric_count(image), stats.mean, stats.median,
             jrn_last_kind(image));
}

void met_header(size_t matched, size_t shown, char *out, size_t cap)
{
    snprintf(out, cap, "OK LEADERBOARD matched=%zu shown=%zu", matched, shown);
}

void met_row(int rank, const Image *image, char *out, size_t cap)
{
    snprintf(out, cap, "ROW rank=%d id=%s state=%s coverage_bp=%d erased=%d rev=%d",
             rank, image->id, dom_state(image), dom_coverage(image),
             dom_erased(image), image->journal_count);
}
