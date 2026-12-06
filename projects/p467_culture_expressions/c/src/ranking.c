#include "app.h"

static int compare_records(const void *left_ptr, const void *right_ptr) {
    const Record *left = (const Record *)left_ptr;
    const Record *right = (const Record *)right_ptr;
    if (left->rating != right->rating) {
        return right->rating - left->rating;
    }
    if (left->duration != right->duration) {
        return left->duration - right->duration;
    }
    return strcmp(left->id, right->id);
}

const char *ranking_parse(int argc, char **argv, char *form, size_t form_size, int *count) {
    if (argc != 2) {
        return "SYNTAX";
    }
    if (strcmp(argv[0], "*") != 0 && !valid_form(argv[0])) {
        return "FORM";
    }
    snprintf(form, form_size, "%s", argv[0]);
    if (!parse_uint(argv[1], count) || *count < 1 || *count > MAX_RECORDS) {
        return "RANGE";
    }
    return NULL;
}

int ranking_list(const Store *store, const char *form, int count, Record *selected) {
    int found = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        if (strcmp(form, "*") == 0 || strcmp(store->records[pos].form, form) == 0) {
            selected[found] = store->records[pos];
            found += 1;
        }
    }
    qsort(selected, (size_t)found, sizeof(Record), compare_records);
    if (count < found) {
        found = count;
    }
    return found;
}
