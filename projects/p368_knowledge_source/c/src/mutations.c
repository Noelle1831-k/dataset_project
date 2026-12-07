#include "app.h"

const char *add_item(Store *store, History *history, char **args, int argc,
                     char *result, size_t capacity) {
    if (argc != 5) {
        return "ERR ARG";
    }
    if (!valid_id(args[0]) || !valid_text(args[1], MAX_TITLE) ||
        !valid_text(args[2], MAX_CATEGORY)) {
        return "ERR ARG";
    }
    int year = 0;
    int rating = 0;
    if (!parse_integer(args[3], &year) || !parse_integer(args[4], &rating)) {
        return "ERR ARG";
    }
    if (year < 0 || year > 2100 || rating < 0 || rating > 100) {
        return "ERR RANGE";
    }
    if (store_exists(store, args[0])) {
        return "ERR DUP";
    }
    if (store_count(store) >= store->capacity) {
        return "ERR FULL";
    }
    char action[MAX_ACTION];
    snprintf(action, sizeof(action), "ADD %s", args[0]);
    if (!history_record(history, store, action)) {
        return "ERR FULL";
    }
    Item item;
    memset(&item, 0, sizeof(item));
    snprintf(item.ident, sizeof(item.ident), "%s", args[0]);
    snprintf(item.title, sizeof(item.title), "%s", args[1]);
    snprintf(item.category, sizeof(item.category), "%s", args[2]);
    item.year = year;
    item.rating = rating;
    store_insert(store, &item);
    snprintf(result, capacity, "OK ADD %s", args[0]);
    return result;
}

const char *edit_item(Store *store, History *history, char **args, int argc,
                      char *result, size_t capacity) {
    if (argc != 3) {
        return "ERR ARG";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    Item *item = store_find(store, args[0]);
    if (item == NULL) {
        return "ERR MISS";
    }
    const char *field = args[1];
    const char *value = args[2];
    if (strcmp(field, "title") == 0 || strcmp(field, "category") == 0 ||
        strcmp(field, "note") == 0) {
        int limit = strcmp(field, "category") == 0 ? MAX_CATEGORY : MAX_TITLE;
        if (!valid_text(value, limit)) {
            return "ERR ARG";
        }
        if (strcmp(field, "note") == 0 && item->note_count >= MAX_NOTES) {
            return "ERR LIMIT";
        }
    } else if (strcmp(field, "year") == 0 || strcmp(field, "rating") == 0 ||
               strcmp(field, "bookmark") == 0 || strcmp(field, "highlight") == 0) {
        int number = 0;
        if (!parse_integer(value, &number)) {
            return "ERR ARG";
        }
        if (strcmp(field, "year") == 0 && (number < 0 || number > 2100)) {
            return "ERR RANGE";
        }
        if (strcmp(field, "rating") == 0 && (number < 0 || number > 100)) {
            return "ERR RANGE";
        }
        if ((strcmp(field, "bookmark") == 0 || strcmp(field, "highlight") == 0) &&
            (number < 0 || number > 1)) {
            return "ERR RANGE";
        }
    } else {
        return "ERR FIELD";
    }
    char action[MAX_ACTION];
    snprintf(action, sizeof(action), "EDIT %s %s", args[0], field);
    if (!history_record(history, store, action)) {
        return "ERR FULL";
    }
    if (strcmp(field, "title") == 0) {
        snprintf(item->title, sizeof(item->title), "%s", value);
    } else if (strcmp(field, "category") == 0) {
        snprintf(item->category, sizeof(item->category), "%s", value);
    } else if (strcmp(field, "year") == 0) {
        parse_integer(value, &item->year);
    } else if (strcmp(field, "rating") == 0) {
        parse_integer(value, &item->rating);
    } else if (strcmp(field, "bookmark") == 0) {
        parse_integer(value, &item->bookmark);
    } else if (strcmp(field, "highlight") == 0) {
        parse_integer(value, &item->highlight);
    } else {
        snprintf(item->notes[item->note_count], MAX_NOTE + 1, "%s", value);
        item->note_count += 1;
    }
    snprintf(result, capacity, "OK EDIT %s %s", args[0], field);
    return result;
}

const char *delete_item(Store *store, History *history, char **args, int argc,
                        char *result, size_t capacity) {
    if (argc != 1) {
        return "ERR ARG";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    if (!store_exists(store, args[0])) {
        return "ERR MISS";
    }
    char action[MAX_ACTION];
    snprintf(action, sizeof(action), "DEL %s", args[0]);
    if (!history_record(history, store, action)) {
        return "ERR FULL";
    }
    store_remove(store, args[0]);
    snprintf(result, capacity, "OK DEL %s", args[0]);
    return result;
}
