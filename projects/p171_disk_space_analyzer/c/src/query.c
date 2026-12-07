#include "app.h"

bool entry_matches(const Entry *entry, const char *folder, long long min_kb) {
    if (entry->size < min_kb) {
        return false;
    }
    if (strcmp(folder, "*") == 0) {
        return true;
    }
    return strcmp(entry->folder, folder) == 0;
}

int query_scan(const Store *store, const char *folder, long long min_kb, Entry *out, int max_rows) {
    Entry live[CAPACITY];
    int total = store_live(store, live, CAPACITY);
    int picked = 0;
    for (int i = 0; i < total; ++i) {
        if (entry_matches(&live[i], folder, min_kb) && picked < max_rows) {
            out[picked] = live[i];
            picked += 1;
        }
    }
    sort_entries(out, picked);
    return picked;
}

int list_rows(const Store *store, const char *folder, long long min_kb,
              char out[][LINE_MAX], int max_lines) {
    Entry rows[CAPACITY];
    int count = query_scan(store, folder, min_kb, rows, CAPACITY);
    if (max_lines < 1) {
        return 0;
    }
    snprintf(out[0], LINE_MAX, "OK %d", count);
    int lines = 1;
    for (int i = 0; i < count && lines < max_lines; ++i) {
        snprintf(out[lines], LINE_MAX, "%d %s %lld %s", rows[i].eid, rows[i].name,
                 rows[i].size, rows[i].folder);
        lines += 1;
    }
    return lines;
}
