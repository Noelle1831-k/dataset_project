#include "common.h"

static StatusCode bounded(int64_t value, int64_t low, int64_t high, int64_t *out) {
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

static StatusCode require_fields(const Fields *fields, const char *const *names,
                                 int count) {
    for (int index = 0; index < count; index++) {
        if (!lex_has(fields, names[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode dom_build(const Fields *fields, Item *out) {
    static const char *const allowed[] = {
        "id", "name", "cat", "qty", "cents", "priority"
    };
    const char *id;
    const char *name;
    const char *cat;
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = lex_allowed(fields, allowed, 6);
    if (status != ST_OK) {
        return status;
    }
    status = require_fields(fields, allowed, 6);
    if (status != ST_OK) {
        return status;
    }
    status = lex_field(fields, "id", &id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_field(fields, "name", &name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_field(fields, "cat", &cat);
    if (status != ST_OK) {
        return status;
    }
    if (strlen(id) > 16 || strlen(name) > 20 || strlen(cat) > 16) {
        return ST_BAD_ARG;
    }
    strcpy(out->id, id);
    strcpy(out->name, name);
    strcpy(out->cat, cat);
    status = lex_int(fields, "qty", 0, &out->qty);
    if (status != ST_OK || bounded(out->qty, 1, 999, &out->qty) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(fields, "cents", 0, &out->cents);
    if (status != ST_OK || bounded(out->cents, 0, 99999, &out->cents) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(fields, "priority", 0, &out->priority);
    if (status != ST_OK || bounded(out->priority, 0, 100, &out->priority) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_update(const Item *current, const Fields *fields, Item *out) {
    static const char *const allowed[] = {"id", "qty", "cents", "priority"};
    int64_t value;
    StatusCode status;
    status = lex_allowed(fields, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    if (!lex_has(fields, "id") || fields->count == 1) {
        return ST_BAD_ARG;
    }
    *out = *current;
    status = lex_int(fields, "qty", current->qty, &value);
    if (status != ST_OK || bounded(value, 1, 999, &out->qty) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(fields, "cents", current->cents, &value);
    if (status != ST_OK || bounded(value, 0, 99999, &out->cents) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_int(fields, "priority", current->priority, &value);
    if (status != ST_OK || bounded(value, 0, 100, &out->priority) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_require_id(const Fields *fields, const char **out) {
    return lex_field(fields, "id", out);
}
