#include "app.h"

static bool read_fields(char args[][TOKEN_MAX], int argc, Record *record) {
    if (argc != 5) {
        return false;
    }
    int id = 0;
    int score = 0;
    int active = 0;
    if (!parse_id(args[0], &id) || !parse_score(args[2], &score) || !parse_active(args[4], &active)) {
        return false;
    }
    if (!is_word(args[1]) || !is_word(args[3])) {
        return false;
    }
    record->id = id;
    record->score = score;
    record->active = active;
    snprintf(record->name, sizeof(record->name), "%s", args[1]);
    snprintf(record->city, sizeof(record->city), "%s", args[3]);
    return true;
}

void add_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap) {
    if (argc != 5) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(record));
    if (!read_fields(args, argc, &record)) {
        snprintf(out, cap, "ERR VALUE");
        return;
    }
    if (store_find(store, record.id) != NULL) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    history_record(history, store);
    store_add(store, &record);
    snprintf(out, cap, "OK ADD %d", record.id);
}

void update_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap) {
    if (argc != 5) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(record));
    if (!read_fields(args, argc, &record)) {
        snprintf(out, cap, "ERR VALUE");
        return;
    }
    if (store_find(store, record.id) == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record(history, store);
    store_add(store, &record);
    snprintf(out, cap, "OK UPDATE %d", record.id);
}

void delete_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap) {
    if (argc != 1) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    int id = 0;
    if (!parse_id(args[0], &id)) {
        snprintf(out, cap, "ERR VALUE");
        return;
    }
    if (store_find(store, id) == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record(history, store);
    store_remove(store, id);
    snprintf(out, cap, "OK DELETE %d", id);
}

static void upper_word(const char *source, char *dest) {
    size_t index = 0;
    while (source[index] != '\0') {
        char ch = source[index];
        dest[index] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 32) : ch;
        index += 1;
    }
    dest[index] = '\0';
}

static int deduplicate(Store *store, History *history, const char *field) {
    history_record(history, store);
    RecordVec records;
    store_collect(store, &records);
    Record *seen = NULL;
    if (records.len > 0) {
        seen = malloc(records.len * sizeof(Record));
    }
    int removed = 0;
    size_t seen_count = 0;
    size_t index = 0;
    while (index < records.len) {
        Record *record = &records.items[index];
        const char *key = strcmp(field, "name") == 0 ? record->name : record->city;
        bool duplicate = false;
        size_t scan = 0;
        while (scan < seen_count) {
            const char *other = strcmp(field, "name") == 0 ? seen[scan].name : seen[scan].city;
            if (strcmp(key, other) == 0) {
                duplicate = true;
                break;
            }
            scan += 1;
        }
        if (duplicate) {
            store_remove(store, record->id);
            removed += 1;
        } else if (seen != NULL) {
            seen[seen_count] = *record;
            seen_count += 1;
        }
        index += 1;
    }
    free(seen);
    free(records.items);
    return removed;
}

void format_data(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap) {
    if (argc < 1) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    if (strcmp(args[0], "DEDUP") == 0) {
        if (argc != 2 || (strcmp(args[1], "name") != 0 && strcmp(args[1], "city") != 0)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        snprintf(out, cap, "OK FORMAT %d", deduplicate(store, history, args[1]));
        return;
    }
    if (strcmp(args[0], "SCALE") == 0) {
        if (argc != 3 || strcmp(args[1], "score") != 0) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        int pct = 0;
        if (!parse_pct(args[2], &pct)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        history_record(history, store);
        RecordVec records;
        store_collect(store, &records);
        int changed = 0;
        size_t index = 0;
        while (index < records.len) {
            Record *record = store_find(store, records.items[index].id);
            int value = record->score * pct / 100;
            if (value > 1000) {
                value = 1000;
            }
            if (value != record->score) {
                record->score = value;
                changed += 1;
            }
            index += 1;
        }
        free(records.items);
        snprintf(out, cap, "OK FORMAT %d", changed);
        return;
    }
    if (strcmp(args[0], "UPPER") == 0) {
        if (argc != 2 || (strcmp(args[1], "name") != 0 && strcmp(args[1], "city") != 0)) {
            snprintf(out, cap, "ERR VALUE");
            return;
        }
        history_record(history, store);
        RecordVec records;
        store_collect(store, &records);
        int changed = 0;
        size_t index = 0;
        while (index < records.len) {
            Record *record = store_find(store, records.items[index].id);
            char value[32];
            if (strcmp(args[1], "name") == 0) {
                upper_word(record->name, value);
                if (strcmp(value, record->name) != 0) {
                    snprintf(record->name, sizeof(record->name), "%s", value);
                    changed += 1;
                }
            } else {
                upper_word(record->city, value);
                if (strcmp(value, record->city) != 0) {
                    snprintf(record->city, sizeof(record->city), "%s", value);
                    changed += 1;
                }
            }
            index += 1;
        }
        free(records.items);
        snprintf(out, cap, "OK FORMAT %d", changed);
        return;
    }
    snprintf(out, cap, "ERR VALUE");
}
