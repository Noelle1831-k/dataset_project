#include "app.h"

int query_filter(const char *text, char *category, int *has_filter) {
    if (strcmp(text, "*") == 0) {
        category[0] = '\0';
        *has_filter = 0;
        return 1;
    }
    if (!valid_category(text)) {
        category[0] = '\0';
        *has_filter = 0;
        return 0;
    }
    copy_text(category, text, MAX_TOKEN);
    *has_filter = 1;
    return 1;
}

int query_list(Store *store, const char *category, int has_filter, int offset, int limit,
               Entry *out) {
    int total = store_entries_by_id(store, out);
    int keep = 0;
    for (int index = 0; index < total; index += 1) {
        if (has_filter && strcmp(out[index].category, category) != 0) {
            continue;
        }
        if (keep != index) {
            out[keep] = out[index];
        }
        keep += 1;
    }
    int start = offset;
    if (start > keep) {
        start = keep;
    }
    int end = start + limit;
    if (end > keep) {
        end = keep;
    }
    if (end < start) {
        end = start;
    }
    int window = end - start;
    for (int index = 0; index < window; index += 1) {
        out[index] = out[start + index];
    }
    return window;
}
