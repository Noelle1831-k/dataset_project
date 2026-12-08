#include "common.h"

static bool update_key(const char *key) {
    return strcmp(key, "color") == 0 || strcmp(key, "opacity") == 0 ||
           strcmp(key, "position") == 0 || strcmp(key, "direction") == 0;
}

void ops_init(OperationEngine *engine, Registry *registry) {
    engine->registry = registry;
    jrn_init(&engine->journal);
}

const char *ops_alert(const Entity *entity) {
    if (entity->opacity == 0) return "TRANSPARENT";
    if (entity->opacity == 10000) return "OPAQUE";
    if (entity->position == 0) return "LEADING";
    if (entity->position == 10000) return "TRAILING";
    return "NORMAL";
}

const char *ops_parse_changes(char *tokens[], int count, Changes *changes) {
    int index;
    memset(changes, 0, sizeof(*changes));
    if (count == 0) {
        return "NO_CHANGES";
    }
    for (index = 0; index < count; index++) {
        char *key;
        char *value;
        const char *error = lex_pair(tokens[index], &key, &value);
        if (error != NULL) return error;
        if (!update_key(key)) return "BAD_KEY";
        if ((strcmp(key, "color") == 0 && changes->has_color) ||
            (strcmp(key, "opacity") == 0 && changes->has_opacity) ||
            (strcmp(key, "position") == 0 && changes->has_position) ||
            (strcmp(key, "direction") == 0 && changes->has_direction)) {
            return "DUP_KEY";
        }
        if (strcmp(key, "color") == 0) {
            changes->has_color = true;
            strncpy(changes->color, value, RAW_COLOR_CAP - 1);
            changes->color[RAW_COLOR_CAP - 1] = '\0';
        } else if (strcmp(key, "direction") == 0) {
            error = lex_direction(value);
            if (error != NULL) return error;
            changes->has_direction = true;
            strcpy(changes->direction, value);
        } else {
            int64_t number;
            error = lex_int(value, 0, 10000, &number);
            if (error != NULL) return error;
            if (strcmp(key, "opacity") == 0) {
                changes->has_opacity = true;
                changes->opacity = number;
            } else {
                changes->has_position = true;
                changes->position = number;
            }
        }
    }
    return NULL;
}

const char *ops_create(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap) {
    int64_t opacity;
    int64_t position;
    Entity entity;
    const char *error;
    if (count != 5) return "BAD_ARITY";
    error = lex_int(tokens[2], 0, 10000, &opacity);
    if (error != NULL) return error;
    error = lex_int(tokens[3], 0, 10000, &position);
    if (error != NULL) return error;
    error = dom_build(tokens[0], tokens[1], opacity, position, tokens[4], &entity);
    if (error != NULL) return error;
    error = reg_add(engine->registry, &entity);
    if (error != NULL) return error;
    jrn_record(&engine->journal, JRN_CREATE, &entity, NULL);
    snprintf(out, cap, "CREATED id=%s strength=%" PRId64 " alert=%s",
             entity.ident, dom_strength(&entity), ops_alert(&entity));
    return NULL;
}

const char *ops_update(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap) {
    Entity current;
    Entity updated;
    Changes changes;
    const Entity *found;
    const char *error;
    if (count < 2) return "BAD_ARITY";
    found = reg_get(engine->registry, tokens[0]);
    if (found == NULL) return "NOT_FOUND";
    current = *found;
    error = ops_parse_changes(tokens + 1, count - 1, &changes);
    if (error != NULL) return error;
    error = dom_with_changes(&current, &changes, &updated);
    if (error != NULL) return error;
    if (dom_same(&current, &updated)) return "NOCHANGE";
    error = reg_replace(engine->registry, &updated);
    if (error != NULL) return error;
    jrn_record(&engine->journal, JRN_UPDATE, &updated, &current);
    snprintf(out, cap, "UPDATED id=%s strength=%" PRId64 " alert=%s",
             updated.ident, dom_strength(&updated), ops_alert(&updated));
    return NULL;
}

const char *ops_remove(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap) {
    Entity removed;
    const char *error;
    if (count != 1) return "BAD_ARITY";
    error = reg_remove(engine->registry, tokens[0], &removed);
    if (error != NULL) return error;
    jrn_record(&engine->journal, JRN_REMOVE, &removed, &removed);
    snprintf(out, cap, "REMOVED id=%s remaining=%d", removed.ident,
             engine->registry->count);
    return NULL;
}

const char *ops_rollback(OperationEngine *engine, char *tokens[], int count,
                         char *out, size_t cap) {
    int64_t amount;
    int applied;
    const char *error;
    if (count != 1) return "BAD_ARITY";
    error = lex_int(tokens[0], 0, 1000000, &amount);
    if (error != NULL) return error;
    applied = jrn_rollback(&engine->journal, engine->registry, amount);
    snprintf(out, cap, "ROLLBACK applied=%d remaining=%d", applied,
             jrn_remaining(&engine->journal));
    return NULL;
}
