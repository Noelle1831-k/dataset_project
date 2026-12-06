#include "app.h"

const char *query_parse(int argc, char **argv, Filters *filters) {
    memset(filters, 0, sizeof(Filters));
    for (int pos = 0; pos < argc; pos += 1) {
        char key[16];
        char value[64];
        if (!split_filter(argv[pos], key, sizeof(key), value, sizeof(value))) {
            return "FILTER";
        }
        if (strcmp(key, "culture") == 0) {
            if (!valid_name(value)) {
                return "CULTURE";
            }
            filters->has_culture = true;
            snprintf(filters->culture, sizeof(filters->culture), "%s", value);
        } else if (strcmp(key, "form") == 0) {
            if (!valid_form(value)) {
                return "FORM";
            }
            filters->has_form = true;
            snprintf(filters->form, sizeof(filters->form), "%s", value);
        } else if (strcmp(key, "maxdur") == 0) {
            int number = 0;
            if (!parse_uint(value, &number) || number > 600) {
                return "DURATION";
            }
            filters->has_maxdur = true;
            filters->maxdur = number;
        } else if (strcmp(key, "minrating") == 0) {
            int number = 0;
            if (!parse_uint(value, &number) || number > 100) {
                return "RATING";
            }
            filters->has_minrating = true;
            filters->minrating = number;
        } else {
            return "FILTER";
        }
    }
    return NULL;
}

bool query_matches(const Record *record, const Filters *filters) {
    if (filters->has_culture && strcmp(record->culture, filters->culture) != 0) {
        return false;
    }
    if (filters->has_form && strcmp(record->form, filters->form) != 0) {
        return false;
    }
    if (filters->has_maxdur && record->duration > filters->maxdur) {
        return false;
    }
    if (filters->has_minrating && record->rating < filters->minrating) {
        return false;
    }
    return true;
}

int query_list(const Store *store, const Filters *filters, Record *selected) {
    int count = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        if (query_matches(&store->records[pos], filters)) {
            selected[count] = store->records[pos];
            count += 1;
        }
    }
    for (int left = 0; left < count; left += 1) {
        for (int right = left + 1; right < count; right += 1) {
            if (strcmp(selected[right].id, selected[left].id) < 0) {
                Record temp = selected[left];
                selected[left] = selected[right];
                selected[right] = temp;
            }
        }
    }
    return count;
}
