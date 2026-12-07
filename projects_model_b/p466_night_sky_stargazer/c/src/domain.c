#include "common.h"

static StatusCode dom_kind(const char *text, char *out, size_t cap) {
    if (!lex_name(text, out, cap, false)) return ST_BAD_ARG;
    if (strcmp(out, "STAR") != 0 && strcmp(out, "PLANET") != 0
        && strcmp(out, "GALAXY") != 0 && strcmp(out, "NEBULA") != 0) return ST_BAD_ARG;
    return ST_OK;
}

static StatusCode dom_field(Celestial *object, const char *key, const char *raw) {
    if (strcmp(key, "kind") == 0) return dom_kind(raw, object->kind, sizeof(object->kind));
    if (strcmp(key, "constellation") == 0) {
        if (!lex_name(raw, object->constellation, sizeof(object->constellation), true))
            return ST_BAD_ARG;
        return ST_OK;
    }
    if (strcmp(key, "magnitude") == 0)
        return lex_int(raw, 0, 3000, &object->magnitude) ? ST_OK : ST_BAD_ARG;
    if (strcmp(key, "ra") == 0)
        return lex_int(raw, 0, 35999, &object->ra) ? ST_OK : ST_BAD_ARG;
    if (strcmp(key, "dec") == 0)
        return lex_int(raw, -9000, 9000, &object->dec) ? ST_OK : ST_BAD_ARG;
    return ST_BAD_FIELD;
}

StatusCode dom_build(char **fields, int n, Celestial *out) {
    Celestial object;
    StatusCode status;
    if (n != 6) return ST_SYNTAX;
    if (!lex_identifier(fields[0], object.id, sizeof(object.id))) return ST_BAD_ID;
    status = dom_kind(fields[1], object.kind, sizeof(object.kind));
    if (status != ST_OK) return status;
    if (!lex_int(fields[2], 0, 3000, &object.magnitude)
        || !lex_int(fields[3], 0, 35999, &object.ra)
        || !lex_int(fields[4], -9000, 9000, &object.dec)) return ST_BAD_ARG;
    if (!lex_name(fields[5], object.constellation, sizeof(object.constellation), true))
        return ST_BAD_ARG;
    *out = object;
    return ST_OK;
}

StatusCode dom_apply(const Celestial *base, char **changes, int n, Celestial *out) {
    Celestial updated = *base;
    int i;
    if (n == 0) return ST_SYNTAX;
    for (i = 0; i < n; i++) {
        char *key = NULL, *value = NULL;
        StatusCode status;
        if (!lex_pair(changes[i], &key, &value)) return ST_SYNTAX;
        status = dom_field(&updated, key, value);
        if (status != ST_OK) return status;
    }
    *out = updated;
    return ST_OK;
}
