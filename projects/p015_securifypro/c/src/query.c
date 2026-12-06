#include "app.h"

static int compare_severity_desc(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->severity != b->severity) {
        return b->severity - a->severity;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

bool query_predicate(const Record *record, const char *category, int low, int high) {
    if (strcmp(category, "ALL") != 0 && strcmp(record->category, category) != 0) {
        return false;
    }
    return low <= record->severity && record->severity <= high;
}

int query_filter(const Store *store, const char *category, int low, int high, Record **out) {
    Record *records = NULL;
    Record *selected = NULL;
    int total = store_all(store, &records);
    int count = 0;
    int index = 0;
    if (total == 0) {
        *out = NULL;
        return 0;
    }
    selected = (Record *)malloc((size_t)total * sizeof(Record));
    if (selected == NULL) {
        free(records);
        *out = NULL;
        return 0;
    }
    while (index < total) {
        if (query_predicate(&records[index], category, low, high)) {
            selected[count] = records[index];
            count += 1;
        }
        index += 1;
    }
    free(records);
    if (count == 0) {
        free(selected);
        *out = NULL;
        return 0;
    }
    qsort(selected, (size_t)count, sizeof(Record), compare_severity_desc);
    *out = selected;
    return count;
}

static bool contains_case_insensitive(const char *text, const char *fragment) {
    size_t text_length = strlen(text);
    size_t fragment_length = strlen(fragment);
    size_t start = 0;
    if (fragment_length == 0) {
        return true;
    }
    while (start + fragment_length <= text_length) {
        size_t offset = 0;
        bool same = true;
        while (offset < fragment_length) {
            char left = text[start + offset];
            char right = fragment[offset];
            if (left >= 'A' && left <= 'Z') {
                left = (char)(left + 32);
            }
            if (right >= 'A' && right <= 'Z') {
                right = (char)(right + 32);
            }
            if (left != right) {
                same = false;
                break;
            }
            offset += 1;
        }
        if (same) {
            return true;
        }
        start += 1;
    }
    return false;
}

int query_scan_sources(const Store *store, const char *fragment, Record **out) {
    Record *records = NULL;
    Record *hits = NULL;
    int total = store_all(store, &records);
    int count = 0;
    int index = 0;
    if (total == 0) {
        *out = NULL;
        return 0;
    }
    hits = (Record *)malloc((size_t)total * sizeof(Record));
    if (hits == NULL) {
        free(records);
        *out = NULL;
        return 0;
    }
    while (index < total) {
        if (contains_case_insensitive(records[index].source, fragment)) {
            hits[count] = records[index];
            count += 1;
        }
        index += 1;
    }
    free(records);
    if (count == 0) {
        free(hits);
        *out = NULL;
        return 0;
    }
    *out = hits;
    return count;
}

int query_category_scan(const Store *store, const char *category, int **out) {
    Record *records = NULL;
    int *matches = NULL;
    int total = store_all(store, &records);
    int count = 0;
    int index = 0;
    if (total == 0) {
        *out = NULL;
        return 0;
    }
    matches = (int *)malloc((size_t)total * sizeof(int));
    if (matches == NULL) {
        free(records);
        *out = NULL;
        return 0;
    }
    while (index < total) {
        if (strcmp(records[index].category, category) == 0) {
            matches[count] = records[index].id;
            count += 1;
        }
        index += 1;
    }
    free(records);
    if (count == 0) {
        free(matches);
        *out = NULL;
        return 0;
    }
    *out = matches;
    return count;
}
