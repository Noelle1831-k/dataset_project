#include "common.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t met_median_pages(const int64_t *values, int count) {
    int64_t *copy = NULL;
    int64_t result = 0;
    int middle = 0;
    if (count <= 0) {
        return 0;
    }
    copy = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_ints);
    middle = count / 2;
    if (count % 2 == 1) {
        result = copy[middle];
    } else {
        result = (copy[middle - 1] + copy[middle]) / 2;
    }
    free(copy);
    return result;
}

int64_t met_p90_pages(const int64_t *values, int count) {
    int64_t *copy = NULL;
    int64_t rank = 0;
    int64_t index = 0;
    int64_t result = 0;
    if (count <= 0) {
        return 0;
    }
    copy = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    qsort(copy, (size_t)count, sizeof(int64_t), compare_ints);
    rank = (9 * (int64_t)count + 9) / 10;
    index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    result = copy[index];
    free(copy);
    return result;
}

void met_format_source(const DomSource *source, char *out, size_t cap) {
    snprintf(out, cap,
             "SRC id=%s title=%s category=%s pages=%" PRId64 " quality=%" PRId64
             " highlights=%d coverage_bp=%" PRId64,
             source->id, source->title, source->category, source->pages, source->quality,
             source->span_count, dom_coverage_bp(source));
}

static bool append_line(char *out, size_t cap, size_t *used, const char *text) {
    size_t available = *used < cap ? cap - *used : 0;
    int written = snprintf(out + *used, available, "%s\n", text);
    if (available == 0 || written < 0 || (size_t)written >= available) {
        return false;
    }
    *used += (size_t)written;
    return true;
}

static bool append_number(char *out, size_t cap, size_t *used, const char *label, int64_t value) {
    char line[128];
    snprintf(line, sizeof(line), "%s=%" PRId64, label, value);
    return append_line(out, cap, used, line);
}

StatusCode met_report(const Registry *registry, char *out, size_t cap) {
    size_t used = 0;
    int count = registry->count;
    int index = 0;
    int64_t total_pages = 0;
    int64_t total_quality = 0;
    int64_t total_coverage = 0;
    int64_t *pages = NULL;
    char line[128];
    char top_category[KS_CATEGORY_CAP];
    char largest[KS_ID_CAP];
    snprintf(line, sizeof(line), "OK report version=%" PRId64, registry->version);
    if (!append_line(out, cap, &used, line)) {
        return ST_DOMAIN;
    }
    if (count > 0) {
        pages = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
        if (pages == NULL) {
            return ST_DOMAIN;
        }
    }
    for (index = 0; index < count; index += 1) {
        total_pages += registry->items[index].pages;
        total_quality += registry->items[index].quality;
        total_coverage += dom_coverage_bp(&registry->items[index]);
        pages[index] = registry->items[index].pages;
    }
    snprintf(line, sizeof(line), "records=%d", count);
    if (!append_line(out, cap, &used, line) ||
        !append_number(out, cap, &used, "pages_total", total_pages) ||
        !append_number(out, cap, &used, "pages_mean_bp", count > 0 ? total_pages * 1000 / count : 0) ||
        !append_number(out, cap, &used, "pages_median", met_median_pages(pages, count)) ||
        !append_number(out, cap, &used, "pages_p90", met_p90_pages(pages, count)) ||
        !append_number(out, cap, &used, "quality_mean_bp", count > 0 ? total_quality * 1000 / count : 0) ||
        !append_number(out, cap, &used, "coverage_mean_bp", count > 0 ? total_coverage / count : 0)) {
        free(pages);
        return ST_DOMAIN;
    }
    snprintf(top_category, sizeof(top_category), "-");
    if (count > 0) {
        int best_count = 0;
        int left = 0;
        for (left = 0; left < count; left += 1) {
            char key[KS_CATEGORY_CAP];
            int matches = 0;
            int right = 0;
            dom_lower(registry->items[left].category, key, sizeof(key));
            for (right = 0; right < count; right += 1) {
                if (dom_compare_ci(registry->items[right].category, key) == 0) {
                    matches += 1;
                }
            }
            if (matches > best_count ||
                (matches == best_count && strcmp(top_category, "-") != 0 &&
                 strcmp(key, top_category) < 0)) {
                best_count = matches;
                memcpy(top_category, key, strlen(key) + 1);
            }
        }
    }
    snprintf(largest, sizeof(largest), "-");
    if (count > 0) {
        const DomSource *winner = &registry->items[0];
        for (index = 1; index < count; index += 1) {
            const DomSource *candidate = &registry->items[index];
            if (candidate->pages > winner->pages ||
                (candidate->pages == winner->pages &&
                 dom_compare_ci(candidate->id, winner->id) < 0)) {
                winner = candidate;
            }
        }
        memcpy(largest, winner->id, strlen(winner->id) + 1);
    }
    snprintf(line, sizeof(line), "top_category=%s", top_category);
    if (!append_line(out, cap, &used, line)) {
        free(pages);
        return ST_DOMAIN;
    }
    snprintf(line, sizeof(line), "largest=%s", largest);
    bool okay = append_line(out, cap, &used, line);
    free(pages);
    return okay ? ST_OK : ST_DOMAIN;
}
