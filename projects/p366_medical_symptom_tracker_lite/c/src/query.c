#include "app.h"

int query_less(const Entry *left, const Entry *right) {
    if (left->severity != right->severity) {
        return left->severity > right->severity;
    }
    if (left->duration != right->duration) {
        return left->duration > right->duration;
    }
    return left->id < right->id;
}

int query_matches(App *app, const char *selector, int *out) {
    int found = 0;
    int index = 0;
    while (index < app->count) {
        Entry *item = &app->records[index];
        int keep = 1;
        if (strcmp(selector, "*") != 0) {
            keep = starts_with(item->symptom, selector);
        }
        if (keep) {
            out[found] = index;
            found += 1;
        }
        index += 1;
    }
    return found;
}

static void sort_rows(Entry *rows, int count) {
    int i = 1;
    while (i < count) {
        Entry key = rows[i];
        int j = i - 1;
        while (j >= 0 && query_less(&key, &rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
        i += 1;
    }
}

void handle_list(App *app, char *tok[]) {
    const char *selector = tok[1];
    int picks[MAX_ENTRIES];
    Entry rows[MAX_ENTRIES];
    int found = 0;
    int i = 0;
    if (!is_selector(selector)) {
        printf("ERR BAD_SYMPTOM\n");
        return;
    }
    found = query_matches(app, selector, picks);
    while (i < found) {
        rows[i] = app->records[picks[i]];
        i += 1;
    }
    sort_rows(rows, found);
    i = 0;
    while (i < found) {
        printf("R %d %d %s %d %d\n", rows[i].id, rows[i].day,
               rows[i].symptom, rows[i].severity, rows[i].duration);
        i += 1;
    }
    printf("END %d\n", found);
}

int count_symptoms(App *app) {
    int names = 0;
    int i = 0;
    while (i < app->count) {
        int seen = 0;
        int j = 0;
        while (j < i) {
            if (strcmp(app->records[j].symptom, app->records[i].symptom) == 0) {
                seen = 1;
                break;
            }
            j += 1;
        }
        if (!seen) {
            names += 1;
        }
        i += 1;
    }
    return names;
}
