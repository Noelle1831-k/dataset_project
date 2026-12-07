#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void lower_copy(char *destination, size_t size, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        destination[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    destination[index] = '\0';
}

void do_add(const char *payload) {
    char buffer[768];
    snprintf(buffer, sizeof(buffer), "%s", payload);
    char *fields[8];
    int count = split_fields(buffer, fields, 8);
    if (count != 5) {
        print_error("SYNTAX");
        return;
    }
    const char *item_id = fields[0];
    const char *title = fields[1];
    const char *category = fields[2];
    if (!valid_id(item_id)) {
        print_error("INVALID_ID");
        return;
    }
    if (strlen(title) < 1 || strlen(title) > 120) {
        print_error("INVALID_TITLE");
        return;
    }
    if (!valid_category(category)) {
        print_error("INVALID_CATEGORY");
        return;
    }
    bool ok_minutes = false;
    int minutes = parse_range(fields[3], 1, 600, &ok_minutes);
    if (!ok_minutes) {
        print_error("INVALID_MINUTES");
        return;
    }
    bool ok_rating = false;
    int rating = parse_range(fields[4], 1, 5, &ok_rating);
    if (!ok_rating) {
        print_error("INVALID_RATING");
        return;
    }
    if (store_count() >= MAX_ITEMS) {
        print_error("LIMIT");
        return;
    }
    if (store_find_index(item_id) >= 0) {
        print_error("DUP_ID");
        return;
    }
    history_record("ADD", item_id);
    Item record;
    snprintf(record.id, sizeof(record.id), "%s", item_id);
    snprintf(record.title, sizeof(record.title), "%s", title);
    lower_copy(record.category, sizeof(record.category), category);
    record.minutes = minutes;
    record.rating = rating;
    if (!store_insert(&record)) {
        print_error("LIMIT");
        return;
    }
    printf("OK ADD %s\n", item_id);
}

void do_update(const char *payload) {
    char buffer[768];
    snprintf(buffer, sizeof(buffer), "%s", payload);
    char *fields[8];
    int count = split_fields(buffer, fields, 8);
    if (count != 3) {
        print_error("SYNTAX");
        return;
    }
    const char *item_id = fields[0];
    if (!valid_id(item_id)) {
        print_error("INVALID_ID");
        return;
    }
    bool ok_minutes = false;
    int minutes = parse_range(fields[1], 1, 600, &ok_minutes);
    if (!ok_minutes) {
        print_error("INVALID_MINUTES");
        return;
    }
    bool ok_rating = false;
    int rating = parse_range(fields[2], 1, 5, &ok_rating);
    if (!ok_rating) {
        print_error("INVALID_RATING");
        return;
    }
    Item *record = store_get(item_id);
    if (record == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    history_record("UPDATE", item_id);
    record->minutes = minutes;
    record->rating = rating;
    printf("OK UPDATE %s\n", item_id);
}

void do_delete(const char *payload) {
    char buffer[768];
    snprintf(buffer, sizeof(buffer), "%s", payload);
    char *fields[8];
    int count = split_fields(buffer, fields, 8);
    if (count != 1) {
        print_error("SYNTAX");
        return;
    }
    const char *item_id = fields[0];
    if (!valid_id(item_id)) {
        print_error("INVALID_ID");
        return;
    }
    int index = store_find_index(item_id);
    if (index < 0) {
        print_error("NOT_FOUND");
        return;
    }
    history_record("DELETE", item_id);
    store_remove_at(index);
    printf("OK DELETE %s\n", item_id);
}
