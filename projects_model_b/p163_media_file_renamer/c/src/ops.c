#include "common.h"

static bool name_in_list(const char *name, char values[][MAX_NAME + 1], int count) {
    for (int index = 0; index < count; index++) {
        if (strcmp(name, values[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool key_in_list(const char *key, const char *const *keys, int count) {
    for (int index = 0; index < count; index++) {
        if (strcmp(key, keys[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode ops_shape(const Fields *fields, const char *const *required, int required_count,
                     const char *const *optional, int optional_count) {
    for (int index = 0; index < required_count; index++) {
        if (!fields_has(fields, required[index])) {
            return ST_ARG;
        }
    }
    for (int index = 0; index < fields->count; index++) {
        const char *key = fields->items[index].key;
        if (!key_in_list(key, required, required_count) &&
            !key_in_list(key, optional, optional_count)) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

bool ops_valid_component(const char *text, size_t limit) {
    return text != NULL && *text != '\0' && strlen(text) <= limit &&
           lex_chars_ok(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-");
}

bool ops_valid_template(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > 40) {
        return false;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] == '{') {
            const char *close = strchr(text + index + 1, '}');
            if (close == NULL) {
                return false;
            }
            size_t length = (size_t)(close - (text + index + 1));
            if (!((length == 2 && strncmp(text + index + 1, "id", 2) == 0) ||
                  (length == 4 && strncmp(text + index + 1, "kind", 4) == 0) ||
                  (length == 3 && strncmp(text + index + 1, "idx", 3) == 0))) {
                return false;
            }
            index = (size_t)(close - text) + 1;
        } else if (text[index] == '}' ||
                   strchr("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-",
                          text[index]) == NULL) {
            return false;
        } else {
            index++;
        }
    }
    return true;
}

bool ops_render_template(const char *text, const MediaFile *record, int index,
                         char *out, size_t capacity) {
    size_t written = 0;
    size_t pos = 0;
    while (text[pos] != '\0') {
        const char *piece = NULL;
        char number[16];
        size_t length = 0;
        if (text[pos] != '{') {
            piece = text + pos;
            length = 1;
            pos++;
        } else {
            const char *close = strchr(text + pos + 1, '}');
            if (close == NULL) {
                return false;
            }
            size_t key_length = (size_t)(close - (text + pos + 1));
            if (key_length == 2) {
                piece = record->id;
            } else if (key_length == 4) {
                piece = record->kind;
            } else {
                snprintf(number, sizeof(number), "%d", index);
                piece = number;
            }
            length = strlen(piece);
            pos = (size_t)(close - text) + 1;
        }
        if (written + length >= capacity) {
            return false;
        }
        memcpy(out + written, piece, length);
        written += length;
    }
    out[written] = '\0';
    return true;
}

void ops_register(Registry *registry, Journal *journal, const Fields *fields, Reply *reply) {
    const char *required[] = {"id", "name", "kind", "size", "folder"};
    StatusCode code = ops_shape(fields, required, 5, NULL, 0);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    char id[MAX_ID + 1];
    code = lex_parse_id(fields_get(fields, "id"), id, sizeof(id));
    int64_t size = 0;
    if (code == ST_OK) {
        code = lex_parse_size(fields_get(fields, "size"), &size);
    }
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    MediaFile record;
    code = dom_build_record(&record, id, fields_get(fields, "name"),
                            fields_get(fields, "kind"), size, fields_get(fields, "folder"));
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    if (!reg_add(registry, &record)) {
        reply->status = ST_EXISTS;
        return;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    strcpy(snapshot.id, id);
    snapshot.existed = false;
    jrn_record(journal, &snapshot, 1);
    reply_push(reply, "OK REGISTER id=%s total=%d", id, reg_count(registry));
}

void ops_update(Registry *registry, Journal *journal, const Fields *fields, Reply *reply) {
    const char *required[] = {"id", "field", "value"};
    StatusCode code = ops_shape(fields, required, 3, NULL, 0);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    char id[MAX_ID + 1];
    code = lex_parse_id(fields_get(fields, "id"), id, sizeof(id));
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    MediaFile *record = reg_get(registry, id);
    if (record == NULL) {
        reply->status = ST_NOT_FOUND;
        return;
    }
    const char *field = fields_get(fields, "field");
    if (strcmp(field, "name") != 0 && strcmp(field, "kind") != 0 &&
        strcmp(field, "size") != 0 && strcmp(field, "folder") != 0) {
        reply->status = ST_ARG;
        return;
    }
    FieldValue value = dom_decode_field(field, fields_get(fields, "value"));
    if (value.status != ST_OK) {
        reply->status = value.status;
        return;
    }
    if (strcmp(field, "name") == 0 && reg_name_used(registry, value.text, id)) {
        reply->status = ST_EXISTS;
        return;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    strcpy(snapshot.id, id);
    snapshot.existed = true;
    snapshot.before = dom_clone(record);
    dom_assign_field(record, field, &value);
    jrn_record(journal, &snapshot, 1);
    reply_push(reply, "OK UPDATE id=%s field=%s value=%s", id, field, value.text);
}

void ops_remove(Registry *registry, Journal *journal, const Fields *fields, Reply *reply) {
    const char *required[] = {"id"};
    StatusCode code = ops_shape(fields, required, 1, NULL, 0);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    char id[MAX_ID + 1];
    code = lex_parse_id(fields_get(fields, "id"), id, sizeof(id));
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    MediaFile removed;
    if (!reg_remove(registry, id, &removed)) {
        reply->status = ST_NOT_FOUND;
        return;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    strcpy(snapshot.id, id);
    snapshot.existed = true;
    snapshot.before = removed;
    jrn_record(journal, &snapshot, 1);
    reply_push(reply, "OK REMOVE id=%s total=%d", id, reg_count(registry));
}

void ops_rename(Registry *registry, Journal *journal, const Fields *fields, Reply *reply) {
    const char *required[] = {"mode", "value"};
    const char *optional[] = {"kind", "folder", "dest", "dry"};
    StatusCode code = ops_shape(fields, required, 2, optional, 4);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    const char *mode = fields_get(fields, "mode");
    const char *value = fields_get(fields, "value");
    if (strcmp(mode, "prefix") != 0 && strcmp(mode, "suffix") != 0 &&
        strcmp(mode, "template") != 0) {
        reply->status = ST_VALUE;
        return;
    }
    if (strcmp(mode, "template") == 0) {
        if (!ops_valid_template(value)) {
            reply->status = ST_VALUE;
            return;
        }
    } else if (!ops_valid_component(value, 20)) {
        reply->status = ST_VALUE;
        return;
    }
    char kind[8] = "all";
    if (fields_has(fields, "kind") && strcmp(fields_get(fields, "kind"), "all") != 0) {
        const char *allowed[] = {"audio", "image", "video"};
        code = lex_parse_enum(fields_get(fields, "kind"), allowed, 3, kind, sizeof(kind));
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    char folder[MAX_FOLDER + 1] = "all";
    if (fields_has(fields, "folder") && strcmp(fields_get(fields, "folder"), "all") != 0) {
        code = lex_parse_folder(fields_get(fields, "folder"), folder, sizeof(folder));
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    char dest[MAX_FOLDER + 1];
    bool has_dest = fields_has(fields, "dest");
    if (has_dest) {
        code = lex_parse_folder(fields_get(fields, "dest"), dest, sizeof(dest));
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    int64_t dry = 0;
    if (fields_has(fields, "dry")) {
        code = lex_parse_int(fields_get(fields, "dry"), 0, 1, &dry);
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    MediaFile all[MAX_RECORDS];
    int all_count = reg_records_sorted(registry, all);
    MediaFile matches[MAX_RECORDS];
    int match_count = 0;
    for (int index = 0; index < all_count; index++) {
        bool kind_match = strcmp(kind, "all") == 0 || strcmp(all[index].kind, kind) == 0;
        bool folder_match = strcmp(folder, "all") == 0 || strcmp(all[index].folder, folder) == 0;
        if (kind_match && folder_match) {
            matches[match_count++] = all[index];
        }
    }
    char used[MAX_RECORDS][MAX_NAME + 1];
    int used_count = 0;
    for (int index = 0; index < all_count; index++) {
        bool selected = false;
        for (int match = 0; match < match_count; match++) {
            if (strcmp(all[index].id, matches[match].id) == 0) {
                selected = true;
                break;
            }
        }
        if (!selected && used_count < MAX_RECORDS) {
            strcpy(used[used_count++], all[index].name);
        }
    }
    typedef struct {
        char id[MAX_ID + 1];
        char old_name[MAX_NAME + 1];
        char new_name[MAX_NAME + 1];
    } Plan;
    Plan plan[MAX_RECORDS];
    int plan_count = 0;
    for (int index = 0; index < match_count; index++) {
        NameParts parts = dom_split_name(matches[index].name);
        if (!parts.ok) {
            reply->status = ST_VALUE;
            return;
        }
        char base[MAX_TOKEN];
        if (strcmp(mode, "prefix") == 0) {
            snprintf(base, sizeof(base), "%s%s", value, parts.stem);
        } else if (strcmp(mode, "suffix") == 0) {
            snprintf(base, sizeof(base), "%s%s", parts.stem, value);
        } else if (!ops_render_template(value, &matches[index], index + 1,
                                        base, sizeof(base))) {
            reply->status = ST_VALUE;
            return;
        }
        if (base[0] == '\0' || strlen(base) > MAX_STEM) {
            reply->status = ST_VALUE;
            return;
        }
        char candidate[MAX_TOKEN];
        char new_name[MAX_TOKEN];
        strcpy(candidate, base);
        snprintf(new_name, sizeof(new_name), "%s.%s", candidate, parts.ext);
        int serial = 1;
        while (name_in_list(new_name, used, used_count)) {
            serial++;
            snprintf(candidate, sizeof(candidate), "%s_%d", base, serial);
            snprintf(new_name, sizeof(new_name), "%s.%s", candidate, parts.ext);
        }
        if (strlen(new_name) > MAX_NAME || !dom_valid_name(new_name)) {
            reply->status = ST_VALUE;
            return;
        }
        if (used_count < MAX_RECORDS) {
            strcpy(used[used_count++], new_name);
        }
        strcpy(plan[plan_count].id, matches[index].id);
        strcpy(plan[plan_count].old_name, matches[index].name);
        strcpy(plan[plan_count].new_name, new_name);
        plan_count++;
    }
    for (int index = 0; index < plan_count; index++) {
        reply_push(reply, "RENAME id=%s old=%s new=%s",
                   plan[index].id, plan[index].old_name, plan[index].new_name);
    }
    if (dry == 0 && plan_count > 0) {
        Snapshot snapshots[MAX_SNAPSHOTS];
        int snapshot_count = 0;
        for (int index = 0; index < plan_count && snapshot_count < MAX_SNAPSHOTS; index++) {
            MediaFile *record = reg_get(registry, plan[index].id);
            if (record == NULL) {
                continue;
            }
            Snapshot *snapshot = &snapshots[snapshot_count++];
            memset(snapshot, 0, sizeof(Snapshot));
            strcpy(snapshot->id, plan[index].id);
            snapshot->existed = true;
            snapshot->before = dom_clone(record);
            strcpy(record->name, plan[index].new_name);
            if (has_dest) {
                strcpy(record->folder, dest);
            }
        }
        jrn_record(journal, snapshots, snapshot_count);
    }
    reply_push(reply, "OK RENAME dry=%" PRId64 " changed=%d", dry, plan_count);
}

void ops_rollback(Registry *registry, Journal *journal, const Fields *fields, Reply *reply) {
    const char *optional[] = {"steps"};
    StatusCode code = ops_shape(fields, NULL, 0, optional, 1);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    int64_t steps = 1;
    if (fields_has(fields, "steps")) {
        code = lex_parse_int(fields_get(fields, "steps"), 1, 1000, &steps);
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    if (jrn_count(journal) == 0) {
        reply->status = ST_EMPTY;
        return;
    }
    int actual = jrn_rollback(journal, (int)steps, registry);
    reply_push(reply, "OK ROLLBACK steps=%d remaining=%d", actual, jrn_count(journal));
}
