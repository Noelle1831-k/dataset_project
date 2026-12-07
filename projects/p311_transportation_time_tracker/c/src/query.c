#include "app.h"

bool query_matches(const Record *rec, const char *mode) {
    if (strcmp(mode, "ALL") == 0) {
        return true;
    }
    return strcmp(rec->mode, mode) == 0;
}

int query_select(const Record *records, int n, const char *mode, Record *out) {
    int kept = 0;
    for (int i = 0; i < n; i += 1) {
        if (query_matches(&records[i], mode)) {
            out[kept] = records[i];
            kept += 1;
        }
    }
    return kept;
}

int query_count_mode(const Record *records, int n, const char *mode) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        if (query_matches(&records[i], mode)) {
            total += 1;
        }
    }
    return total;
}
