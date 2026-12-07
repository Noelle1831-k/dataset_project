#include "app.h"

int add_command(Store *store, History *history, int argc, char **args) {
    if (argc != 5 && argc != 6) {
        return RES_ARGS;
    }
    int fid = 0;
    if (!parse_int_strict(args[0], &fid)) {
        return RES_NUM;
    }
    if (fid <= 0) {
        return RES_RANGE;
    }
    if (!valid_token(args[1], MAX_NAME_LEN) ||
        !valid_token(args[2], MAX_CATEGORY_LEN)) {
        return RES_TOKEN;
    }
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count = 0;
    if (!parse_tags(args[3], tags, &tag_count)) {
        return RES_TAGS;
    }
    int strength = 0;
    if (!parse_int_strict(args[4], &strength)) {
        return RES_NUM;
    }
    if (!within_range(strength, 0, 100)) {
        return RES_RANGE;
    }
    int favorite = 0;
    if (argc == 6) {
        if (!parse_int_strict(args[5], &favorite)) {
            return RES_NUM;
        }
        if (favorite != 0 && favorite != 1) {
            return RES_RANGE;
        }
    }
    if (store_find(store, fid) >= 0) {
        return RES_DUP_ID;
    }
    if (store_count(store) >= MAX_FILTERS) {
        return RES_CAPACITY;
    }
    history_push(history, store);
    Filter record;
    record.id = fid;
    strcpy(record.name, args[1]);
    strcpy(record.category, args[2]);
    record.tag_count = tag_count;
    for (int idx = 0; idx < tag_count; idx += 1) {
        strcpy(record.tags[idx], tags[idx]);
    }
    record.strength = strength;
    record.favorite = favorite;
    store_add(store, &record);
    return RES_OK;
}

int update_command(Store *store, History *history, int argc, char **args) {
    if (argc != 3) {
        return RES_ARGS;
    }
    int fid = 0;
    if (!parse_int_strict(args[0], &fid)) {
        return RES_NUM;
    }
    if (fid <= 0) {
        return RES_RANGE;
    }
    Filter *item = store_find_ptr(store, fid);
    if (item == NULL) {
        return RES_NOT_FOUND;
    }
    const char *field = args[1];
    const char *value = args[2];
    char new_tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int new_tag_count = 0;
    int new_number = 0;
    if (strcmp(field, "name") == 0) {
        if (!valid_token(value, MAX_NAME_LEN)) {
            return RES_TOKEN;
        }
    } else if (strcmp(field, "category") == 0) {
        if (!valid_token(value, MAX_CATEGORY_LEN)) {
            return RES_TOKEN;
        }
    } else if (strcmp(field, "tags") == 0) {
        if (!parse_tags(value, new_tags, &new_tag_count)) {
            return RES_TAGS;
        }
    } else if (strcmp(field, "strength") == 0) {
        if (!parse_int_strict(value, &new_number)) {
            return RES_NUM;
        }
        if (!within_range(new_number, 0, 100)) {
            return RES_RANGE;
        }
    } else if (strcmp(field, "favorite") == 0) {
        if (!parse_int_strict(value, &new_number)) {
            return RES_NUM;
        }
        if (new_number != 0 && new_number != 1) {
            return RES_RANGE;
        }
    } else {
        return RES_FIELD;
    }
    history_push(history, store);
    if (strcmp(field, "name") == 0) {
        strcpy(item->name, value);
    } else if (strcmp(field, "category") == 0) {
        strcpy(item->category, value);
    } else if (strcmp(field, "tags") == 0) {
        item->tag_count = new_tag_count;
        for (int idx = 0; idx < new_tag_count; idx += 1) {
            strcpy(item->tags[idx], new_tags[idx]);
        }
    } else if (strcmp(field, "strength") == 0) {
        item->strength = new_number;
    } else {
        item->favorite = new_number;
    }
    return RES_OK;
}

int delete_command(Store *store, History *history, int argc, char **args) {
    if (argc != 1) {
        return RES_ARGS;
    }
    int fid = 0;
    if (!parse_int_strict(args[0], &fid)) {
        return RES_NUM;
    }
    if (fid <= 0) {
        return RES_RANGE;
    }
    if (store_find(store, fid) < 0) {
        return RES_NOT_FOUND;
    }
    history_push(history, store);
    store_remove(store, fid);
    return RES_OK;
}

int batch_command(Store *store, History *history, int argc, char **args,
                  int *affected) {
    *affected = 0;
    if (argc != 2) {
        return RES_ARGS;
    }
    const char *category = args[0];
    if (strcmp(category, "*") != 0 && !valid_token(category, MAX_CATEGORY_LEN)) {
        return RES_TOKEN;
    }
    int delta = 0;
    if (!parse_int_strict(args[1], &delta)) {
        return RES_NUM;
    }
    if (!within_range(delta, -100, 100)) {
        return RES_RANGE;
    }
    for (int idx = 0; idx < store->count; idx += 1) {
        if (strcmp(category, "*") == 0 ||
            strcmp(store->items[idx].category, category) == 0) {
            *affected += 1;
        }
    }
    if (*affected == 0) {
        return RES_OK;
    }
    history_push(history, store);
    for (int idx = 0; idx < store->count; idx += 1) {
        Filter *item = &store->items[idx];
        if (strcmp(category, "*") != 0 &&
            strcmp(item->category, category) != 0) {
            continue;
        }
        int value = item->strength + delta;
        if (value < 0) {
            value = 0;
        } else if (value > 100) {
            value = 100;
        }
        item->strength = value;
    }
    return RES_OK;
}
