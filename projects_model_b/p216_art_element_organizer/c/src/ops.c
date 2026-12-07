#include "common.h"

static const char *const REGISTER_FIELDS[] = {
    "id", "name", "kind", "tag", "weight"
};
static const char *const UPDATE_FIELDS[] = {
    "id", "name", "kind", "tag", "weight"
};
static const char *const REMOVE_FIELDS[] = {"id"};
static const char *const ROLLBACK_FIELDS[] = {"n"};

Engine *ops_create(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) return NULL;
    reg_init(&engine->registry);
    engine->journal = (Journal *)calloc(1, sizeof(Journal));
    if (engine->journal == NULL) {
        free(engine);
        return NULL;
    }
    jrn_init(engine->journal);
    return engine;
}

void ops_destroy(Engine *engine) {
    if (engine == NULL) return;
    free(engine->journal);
    free(engine);
}

static void ops_record(Engine *engine) {
    jrn_record(engine->journal, &engine->registry);
}

void ops_register(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                  char *out, size_t cap) {
    Fields fields;
    const char *error = NULL;
    Element element;
    if (lex_parse_fields(tokens, ntok, 1, REGISTER_FIELDS, 5,
                         &fields, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (dom_build_element(&fields, &element, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (!reg_add(&engine->registry, &element)) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    ops_record(engine);
    snprintf(out, cap, "OK REGISTER %s", element.id);
}

void ops_update(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                char *out, size_t cap) {
    Fields fields;
    const char *error = NULL;
    if (lex_parse_fields(tokens, ntok, 1, UPDATE_FIELDS, 5,
                         &fields, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    const char *ident = NULL;
    if (!lex_field_get(&fields, "id", &ident) || !lex_valid_id(ident)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Element *target = reg_find(&engine->registry, ident);
    if (target == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    Fields patch;
    patch.count = 0;
    for (int index = 0; index < fields.count; index++) {
        if (strcmp(fields.items[index].key, "id") != 0) {
            patch.items[patch.count++] = fields.items[index];
        }
    }
    if (dom_validate_patch(&patch, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    Element next = *target;
    for (int index = 0; index < patch.count; index++) {
        const char *key = patch.items[index].key;
        const char *value = patch.items[index].value;
        if (strcmp(key, "name") == 0) {
            snprintf(next.name, sizeof(next.name), "%s", value);
        } else if (strcmp(key, "kind") == 0) {
            snprintf(next.kind, sizeof(next.kind), "%s", value);
        } else if (strcmp(key, "tag") == 0) {
            snprintf(next.tag, sizeof(next.tag), "%s", value);
        } else if (strcmp(key, "weight") == 0) {
            int64_t parsed = 0;
            if (lex_parse_int(value, 0, 1000, &parsed, &error) != ST_OK) {
                snprintf(out, cap, "%s", error);
                return;
            }
            next.weight = (int)parsed;
        }
    }
    reg_replace(&engine->registry, &next);
    ops_record(engine);
    snprintf(out, cap, "OK UPDATE %s", ident);
}

void ops_remove(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                char *out, size_t cap) {
    Fields fields;
    const char *error = NULL;
    if (lex_parse_fields(tokens, ntok, 1, REMOVE_FIELDS, 1,
                         &fields, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    const char *ident = NULL;
    if (!lex_field_get(&fields, "id", &ident) || !lex_valid_id(ident)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!reg_remove(&engine->registry, ident)) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    ops_record(engine);
    snprintf(out, cap, "OK REMOVE %s", ident);
}

void ops_rollback(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                  char *out, size_t cap) {
    Fields fields;
    const char *error = NULL;
    if (lex_parse_fields(tokens, ntok, 1, ROLLBACK_FIELDS, 1,
                         &fields, &error) != ST_OK
        || !lex_field_has(&fields, "n")) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const char *text = NULL;
    lex_field_get(&fields, "n", &text);
    int64_t count = 0;
    if (lex_parse_int(text, 1, 1000000, &count, &error) != ST_OK) {
        snprintf(out, cap, "%s", error);
        return;
    }
    Snapshot state;
    if (!jrn_rollback(engine->journal, count, &state)) {
        snprintf(out, cap, "ERR HISTORY");
        return;
    }
    reg_restore(&engine->registry, &state);
    snprintf(out, cap, "OK ROLLBACK %" PRId64, count);
}
