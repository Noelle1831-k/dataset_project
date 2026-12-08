#include "common.h"

static bool key_allowed(const LexedLine *line, const char *const *allowed, size_t count) {
    size_t field_index;
    size_t allowed_index;
    for (field_index = 0; field_index < line->field_count; ++field_index) {
        bool found = false;
        for (allowed_index = 0; allowed_index < count; ++allowed_index) {
            if (strcmp(line->fields[field_index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

static bool has_required(const LexedLine *line, const char *const *names, size_t count) {
    size_t index;
    for (index = 0; index < count; ++index) {
        if (lex_find_field(line, names[index]) == NULL) {
            return false;
        }
    }
    return true;
}

static void upper_copy(char *out, size_t capacity, const char *raw) {
    size_t index;
    size_t length = strlen(raw);
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)raw[index]);
    }
    out[length] = '\0';
}

StatusCode ops_register(OperationEngine *engine, const LexedLine *line,
                        Quest *out, ErrCode *err) {
    static const char *allowed[] = {"id", "name", "category", "difficulty", "objectives", "tags"};
    static const char *required[] = {"id", "name", "category", "difficulty", "objectives"};
    const Field *field;
    Quest quest;
    char category[16];
    StatusCode status;
    if (!key_allowed(line, allowed, 6) || !has_required(line, required, 5)) {
        return fail_with(err, "ARG");
    }
    field = lex_find_field(line, "id");
    if (!lex_valid_token(field->value, QC_MAX_ID, false)) {
        return fail_with(err, "ID");
    }
    field = lex_find_field(line, "name");
    if (!lex_valid_token(field->value, QC_MAX_NAME, true)) {
        return fail_with(err, "ID");
    }
    field = lex_find_field(line, "category");
    upper_copy(category, sizeof(category), field->value);
    if (strcmp(category, "COMBAT") != 0 && strcmp(category, "EXPLORATION") != 0 &&
        strcmp(category, "PUZZLE") != 0 && strcmp(category, "SOCIAL") != 0 &&
        strcmp(category, "COLLECTION") != 0) {
        return fail_with(err, "ENUM");
    }
    memset(&quest, 0, sizeof(quest));
    snprintf(quest.id, sizeof(quest.id), "%s", lex_find_field(line, "id")->value);
    snprintf(quest.name, sizeof(quest.name), "%s", lex_find_field(line, "name")->value);
    snprintf(quest.category, sizeof(quest.category), "%s", category);
    field = lex_find_field(line, "difficulty");
    if (lex_decode_nonneg(field->value, &quest.difficulty, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    field = lex_find_field(line, "objectives");
    if (lex_decode_nonneg(field->value, &quest.objectives, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (quest.difficulty < 1 || quest.difficulty > 5 ||
        quest.objectives < 1 || quest.objectives > 20) {
        return fail_with(err, "RANGE");
    }
    field = lex_find_field(line, "tags");
    if (field != NULL) {
        status = lex_split_tags(field->value, &quest, err);
        if (status != ST_OK) {
            return status;
        }
    }
    snprintf(quest.status, sizeof(quest.status), "ACTIVE");
    if (reg_has(engine->reg, quest.id)) {
        return fail_with(err, "EXISTS");
    }
    status = dom_validate(&quest, err);
    if (status != ST_OK) {
        return status;
    }
    status = reg_insert(engine->reg, &quest, err);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->jrn, &quest, err);
    if (status != ST_OK) {
        return status;
    }
    *out = quest;
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const LexedLine *line,
                      Quest *out, ErrCode *err) {
    static const char *allowed[] = {"id", "done", "status"};
    const Field *id_field;
    const Field *field;
    Quest *current;
    Quest updated;
    const char *requested = NULL;
    char requested_buffer[16];
    const char *status_value;
    int64_t done;
    char status_buffer[16];
    StatusCode status;
    if (!key_allowed(line, allowed, 3) || !has_required(line, allowed, 1)) {
        return fail_with(err, "ARG");
    }
    if (lex_find_field(line, "done") == NULL && lex_find_field(line, "status") == NULL) {
        return fail_with(err, "ARG");
    }
    id_field = lex_find_field(line, "id");
    if (!lex_valid_token(id_field->value, QC_MAX_ID, false)) {
        return fail_with(err, "ID");
    }
    current = reg_get(engine->reg, id_field->value);
    if (current == NULL) {
        return fail_with(err, "NOT_FOUND");
    }
    updated = *current;
    done = current->done;
    field = lex_find_field(line, "done");
    if (field != NULL) {
        if (lex_decode_nonneg(field->value, &done, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (done < 0 || done > current->objectives) {
            return fail_with(err, "RANGE");
        }
    }
    field = lex_find_field(line, "status");
    if (field != NULL) {
        upper_copy(requested_buffer, sizeof(requested_buffer), field->value);
        if (strcmp(requested_buffer, "ACTIVE") != 0 &&
            strcmp(requested_buffer, "PAUSED") != 0 &&
            strcmp(requested_buffer, "COMPLETE") != 0) {
            return fail_with(err, "ENUM");
        }
        requested = requested_buffer;
    } else if (strcmp(current->status, "COMPLETE") != 0) {
        requested = current->status;
    }
    status = dom_canonical_status(done, current->objectives, requested,
                                  &status_value, err);
    if (status != ST_OK) {
        return status;
    }
    snprintf(status_buffer, sizeof(status_buffer), "%s", status_value);
    updated.done = done;
    snprintf(updated.status, sizeof(updated.status), "%s", status_buffer);
    status = dom_validate(&updated, err);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(engine->reg, &updated, err);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->jrn, &updated, err);
    if (status != ST_OK) {
        return status;
    }
    *out = updated;
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const LexedLine *line,
                        Quest *out, int64_t *steps, ErrCode *err) {
    static const char *allowed[] = {"id", "steps"};
    const Field *field;
    Quest restored;
    StatusCode status;
    if (!key_allowed(line, allowed, 2) || !has_required(line, allowed, 2)) {
        return fail_with(err, "ARG");
    }
    field = lex_find_field(line, "id");
    if (!lex_valid_token(field->value, QC_MAX_ID, false)) {
        return fail_with(err, "ID");
    }
    field = lex_find_field(line, "steps");
    if (lex_decode_nonneg(field->value, steps, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (*steps <= 0) {
        return fail_with(err, "RANGE");
    }
    if (!reg_has(engine->reg, lex_find_field(line, "id")->value)) {
        return fail_with(err, "NOT_FOUND");
    }
    status = jrn_rollback(engine->jrn, lex_find_field(line, "id")->value,
                          *steps, &restored, err);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(engine->reg, &restored, err);
    if (status != ST_OK) {
        return status;
    }
    *out = restored;
    return ST_OK;
}
