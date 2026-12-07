#include "app.h"

const char *add_stop(Store *store, char *tokens[], int count,
                     char *output, size_t capacity) {
    if (count != 7) {
        return "ARGS";
    }
    const char *error = validate_id(tokens[1]);
    if (error != NULL) {
        return error;
    }
    int pos;
    int red;
    int green;
    int blue;
    int alpha;
    error = parse_int(tokens[2], 0, 1000, &pos);
    if (error != NULL) {
        return error;
    }
    error = parse_int(tokens[3], 0, 255, &red);
    if (error != NULL) {
        return error;
    }
    error = parse_int(tokens[4], 0, 255, &green);
    if (error != NULL) {
        return error;
    }
    error = parse_int(tokens[5], 0, 255, &blue);
    if (error != NULL) {
        return error;
    }
    error = parse_int(tokens[6], 0, 255, &alpha);
    if (error != NULL) {
        return error;
    }
    if (store_find(store, tokens[1]) >= 0) {
        return "DUP";
    }
    Stop stop;
    snprintf(stop.sid, SID_CAP, "%s", tokens[1]);
    stop.pos = pos;
    stop.r = red;
    stop.g = green;
    stop.b = blue;
    stop.a = alpha;
    if (!store_add(store, &stop)) {
        return "FULL";
    }
    snprintf(output, capacity, "OK ADD %s", tokens[1]);
    return NULL;
}

const char *set_stop(Store *store, char *tokens[], int count,
                     char *output, size_t capacity) {
    if (count != 4) {
        return "ARGS";
    }
    const char *error = validate_id(tokens[1]);
    if (error != NULL) {
        return error;
    }
    const char *field = tokens[2];
    bool is_pos = strcmp(field, "p") == 0;
    bool is_red = strcmp(field, "r") == 0;
    bool is_green = strcmp(field, "g") == 0;
    bool is_blue = strcmp(field, "b") == 0;
    bool is_alpha = strcmp(field, "a") == 0;
    if (!is_pos && !is_red && !is_green && !is_blue && !is_alpha) {
        return "FIELD";
    }
    int high = is_pos ? 1000 : 255;
    int value;
    error = parse_int(tokens[3], 0, high, &value);
    if (error != NULL) {
        return error;
    }
    int index = store_find(store, tokens[1]);
    if (index < 0) {
        return "NOTFOUND";
    }
    if (is_pos) {
        store->items[index].pos = value;
    } else if (is_red) {
        store->items[index].r = value;
    } else if (is_green) {
        store->items[index].g = value;
    } else if (is_blue) {
        store->items[index].b = value;
    } else {
        store->items[index].a = value;
    }
    snprintf(output, capacity, "OK SET %s %s %d", tokens[1], field, value);
    return NULL;
}

const char *delete_stop(Store *store, char *tokens[], int count,
                        char *output, size_t capacity) {
    if (count != 2) {
        return "ARGS";
    }
    const char *error = validate_id(tokens[1]);
    if (error != NULL) {
        return error;
    }
    if (!store_remove(store, tokens[1])) {
        return "NOTFOUND";
    }
    snprintf(output, capacity, "OK DEL %s", tokens[1]);
    return NULL;
}

const char *apply_mutation(Store *store, char *tokens[], int count,
                           char *output, size_t capacity) {
    if (strcmp(tokens[0], "ADD") == 0) {
        return add_stop(store, tokens, count, output, capacity);
    }
    if (strcmp(tokens[0], "SET") == 0) {
        return set_stop(store, tokens, count, output, capacity);
    }
    return delete_stop(store, tokens, count, output, capacity);
}
