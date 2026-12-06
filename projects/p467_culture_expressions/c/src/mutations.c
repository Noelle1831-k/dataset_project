#include "app.h"

const char *mutation_add(Store *store, History *history, int argc, char **argv) {
    if (argc != 6) {
        return "SYNTAX";
    }
    const char *ident = argv[0];
    const char *culture = argv[1];
    const char *form = argv[2];
    const char *title = argv[3];
    if (!valid_id(ident)) {
        return "ID";
    }
    if (!valid_name(culture)) {
        return "CULTURE";
    }
    if (!valid_form(form)) {
        return "FORM";
    }
    if (!valid_title(title)) {
        return "TITLE";
    }
    int duration = 0;
    if (!parse_uint(argv[4], &duration) || duration < 1 || duration > 600) {
        return "DURATION";
    }
    int rating = 0;
    if (!parse_uint(argv[5], &rating) || rating > 100) {
        return "RATING";
    }
    if (store_find(store, ident) != NULL) {
        return "DUP";
    }
    if (store->count >= MAX_RECORDS) {
        return "CAPACITY";
    }
    Record record;
    memset(&record, 0, sizeof(record));
    snprintf(record.id, sizeof(record.id), "%s", ident);
    snprintf(record.culture, sizeof(record.culture), "%s", culture);
    snprintf(record.form, sizeof(record.form), "%s", form);
    snprintf(record.title, sizeof(record.title), "%s", title);
    record.duration = duration;
    record.rating = rating;
    if (!store_add(store, &record)) {
        return "CAPACITY";
    }
    history_record(history, "add", NULL, &record);
    return NULL;
}

const char *mutation_update(Store *store, History *history, int argc, char **argv, char *normalized, size_t size) {
    if (argc != 3) {
        return "SYNTAX";
    }
    const char *ident = argv[0];
    const char *field = argv[1];
    const char *value = argv[2];
    if (!valid_id(ident)) {
        return "ID";
    }
    if (field_index(field) < 0) {
        return "FIELD";
    }
    Record *found = store_find(store, ident);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Record old = *found;
    Record updated = old;
    snprintf(normalized, size, "%s", value);
    if (strcmp(field, "culture") == 0) {
        if (!valid_name(value)) {
            return "CULTURE";
        }
        snprintf(updated.culture, sizeof(updated.culture), "%s", value);
    } else if (strcmp(field, "form") == 0) {
        if (!valid_form(value)) {
            return "FORM";
        }
        snprintf(updated.form, sizeof(updated.form), "%s", value);
    } else if (strcmp(field, "title") == 0) {
        if (!valid_title(value)) {
            return "TITLE";
        }
        snprintf(updated.title, sizeof(updated.title), "%s", value);
    } else if (strcmp(field, "duration") == 0) {
        int number = 0;
        if (!parse_uint(value, &number) || number < 1 || number > 600) {
            return "DURATION";
        }
        updated.duration = number;
        snprintf(normalized, size, "%d", number);
    } else {
        int number = 0;
        if (!parse_uint(value, &number) || number > 100) {
            return "RATING";
        }
        updated.rating = number;
        snprintf(normalized, size, "%d", number);
    }
    if (!store_replace(store, &updated)) {
        return "NOT_FOUND";
    }
    history_record(history, "update", &old, &updated);
    return NULL;
}

const char *mutation_remove(Store *store, History *history, int argc, char **argv) {
    if (argc != 1) {
        return "SYNTAX";
    }
    const char *ident = argv[0];
    if (!valid_id(ident)) {
        return "ID";
    }
    Record *found = store_find(store, ident);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Record old = *found;
    if (!store_remove(store, ident)) {
        return "NOT_FOUND";
    }
    history_record(history, "remove", &old, NULL);
    return NULL;
}
