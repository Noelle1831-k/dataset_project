#include "app.h"

const char *create_row(Store *store, History *history, char args[][MAX_WORD], char *msg) {
    int id = 0;
    int score = 0;
    char name[MAX_TOKEN + 1];
    char city[MAX_TOKEN + 1];
    if (!parse_id(args[0], &id)) {
        return "ERR ID";
    }
    if (!validate_text(args[1], name) || !validate_text(args[3], city)) {
        return "ERR VALUE";
    }
    if (!parse_score(args[2], &score)) {
        return "ERR SCORE";
    }
    if (store_get(store, id, &(Record){0})) {
        return "ERR EXISTS";
    }
    Record record;
    record.id = id;
    memcpy(record.name, name, strlen(name) + 1);
    memcpy(record.city, city, strlen(city) + 1);
    record.score = score;
    if (!store_insert(store, &record)) {
        return "ERR CAPACITY";
    }
    history_record(history, ACTION_CREATE, &record);
    snprintf(msg, 64, "OK CREATE %d", id);
    return msg;
}

const char *update_row(Store *store, History *history, char args[][MAX_WORD], char *msg) {
    int id = 0;
    if (!parse_id(args[0], &id)) {
        return "ERR ID";
    }
    if (!valid_field(args[1])) {
        return "ERR FIELD";
    }
    Record current;
    if (!store_get(store, id, &current)) {
        return "ERR NOT_FOUND";
    }
    int score = 0;
    char text[MAX_TOKEN + 1];
    if (strcmp(args[1], "score") == 0) {
        if (!parse_score(args[2], &score)) {
            return "ERR SCORE";
        }
    } else if (!validate_text(args[2], text)) {
        return "ERR VALUE";
    }
    Record before = current;
    if (strcmp(args[1], "score") == 0) {
        current.score = score;
    } else if (strcmp(args[1], "name") == 0) {
        memcpy(current.name, text, strlen(text) + 1);
    } else {
        memcpy(current.city, text, strlen(text) + 1);
    }
    store_replace(store, &current);
    history_record(history, ACTION_UPDATE, &before);
    snprintf(msg, 64, "OK UPDATE %d", id);
    return msg;
}

const char *delete_row(Store *store, History *history, char args[][MAX_WORD], char *msg) {
    int id = 0;
    if (!parse_id(args[0], &id)) {
        return "ERR ID";
    }
    Record current;
    if (!store_remove(store, id, &current)) {
        return "ERR NOT_FOUND";
    }
    history_record(history, ACTION_DELETE, &current);
    snprintf(msg, 64, "OK DELETE %d", id);
    return msg;
}
