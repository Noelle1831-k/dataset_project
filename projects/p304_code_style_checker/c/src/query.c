#include "app.h"

bool app_query_matches(const CodeFile *record, const char *lang_filter) {
    if (strcmp(lang_filter, "*") == 0) {
        return true;
    }
    return strcmp(record->lang, lang_filter) == 0;
}

int app_query_select(Store *store, const char *lang_filter, CodeFile *rows[], int max_rows) {
    int count = 0;
    for (int index = 0; index < app_store_count(store); index += 1) {
        CodeFile *record = app_store_at(store, index);
        if (record == NULL) {
            continue;
        }
        if (!app_query_matches(record, lang_filter)) {
            continue;
        }
        if (count >= max_rows) {
            break;
        }
        rows[count] = record;
        count += 1;
    }
    return count;
}
