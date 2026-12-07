#include "app.h"

bool entry_matches(const FileEntry *entry, const char *lang, const char *kind) {
    if (strcmp(lang, "*") != 0 && strcmp(entry->lang, lang) != 0) {
        return false;
    }
    if (strcmp(kind, "*") != 0 && strcmp(entry->kind, kind) != 0) {
        return false;
    }
    return true;
}

int query_collect(const Store *store, const char *lang, const char *kind,
                  FileEntry *out, int capacity) {
    int count = 0;
    int index = 0;
    for (index = 0; index < store->count && count < capacity; index += 1) {
        if (entry_matches(&store->items[index], lang, kind)) {
            out[count] = store->items[index];
            count += 1;
        }
    }
    return count;
}
