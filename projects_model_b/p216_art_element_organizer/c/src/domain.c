#include "common.h"

static const char *const KINDS[] = {"image", "icon", "shape", "layer"};
static const int KIND_COUNT = 4;
static const int MAX_WEIGHT = 1000;

int dom_is_kind(const char *kind) {
    for (int index = 0; index < KIND_COUNT; index++) {
        if (strcmp(kind, KINDS[index]) == 0) return 1;
    }
    return 0;
}

StatusCode dom_build_element(const Fields *fields, Element *element,
                             const char **error) {
    if (fields->count != 5) {
        *error = "ERR ARG";
        return ST_BAD_ARG;
    }
    const char *id = NULL;
    const char *name = NULL;
    const char *kind = NULL;
    const char *tag = NULL;
    const char *weight = NULL;
    if (!lex_field_get(fields, "id", &id) || !lex_field_get(fields, "name", &name)
        || !lex_field_get(fields, "kind", &kind) || !lex_field_get(fields, "tag", &tag)
        || !lex_field_get(fields, "weight", &weight)) {
        *error = "ERR ARG";
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(id) || !lex_valid_text(name, 20) || !lex_valid_text(tag, 20)
        || !dom_is_kind(kind)) {
        *error = "ERR ARG";
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    if (lex_parse_int(weight, 0, MAX_WEIGHT, &parsed, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(element->id, sizeof(element->id), "%s", id);
    snprintf(element->name, sizeof(element->name), "%s", name);
    snprintf(element->kind, sizeof(element->kind), "%s", kind);
    snprintf(element->tag, sizeof(element->tag), "%s", tag);
    element->weight = (int)parsed;
    return ST_OK;
}

StatusCode dom_validate_patch(const Fields *patch, const char **error) {
    if (patch->count == 0) {
        *error = "ERR ARG";
        return ST_BAD_ARG;
    }
    for (int index = 0; index < patch->count; index++) {
        const char *key = patch->items[index].key;
        const char *value = patch->items[index].value;
        if (strcmp(key, "name") == 0 || strcmp(key, "tag") == 0) {
            if (!lex_valid_text(value, 20)) {
                *error = "ERR ARG";
                return ST_BAD_ARG;
            }
        } else if (strcmp(key, "kind") == 0) {
            if (!dom_is_kind(value)) {
                *error = "ERR ARG";
                return ST_BAD_ARG;
            }
        } else if (strcmp(key, "weight") == 0) {
            int64_t parsed = 0;
            if (lex_parse_int(value, 0, MAX_WEIGHT, &parsed, error) != ST_OK) {
                return ST_BAD_ARG;
            }
        }
    }
    return ST_OK;
}
