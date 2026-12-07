#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "name", "group"};
static const char *const UPDATE_KEYS[] = {"id", "add", "index", "value"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"steps"};
static const char *const ID_KEY[] = {"id"};
static const char *const STEPS_KEY[] = {"steps"};

StatusCode ops_register(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity) {
    StatusCode status = lex_check_allowed(line, REGISTER_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(line, REGISTER_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    char ident[P218_MAX_ID + 1];
    char name[P218_MAX_LABEL + 1];
    char group[P218_MAX_LABEL + 1];
    status = lex_id(lex_get(line, "id"), ident, sizeof(ident));
    if (status != ST_OK) {
        return status;
    }
    status = lex_label(lex_get(line, "name"), name, sizeof(name));
    if (status != ST_OK) {
        return status;
    }
    const char *group_text = lex_get(line, "group");
    status = lex_label(group_text == NULL ? "default" : group_text, group, sizeof(group));
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, ident) != NULL) {
        return ST_EXISTS;
    }
    status = jrn_record(journal, "REGISTER", registry);
    if (status != ST_OK) {
        return status;
    }
    Dataset *dataset = dom_create(ident, name, group);
    if (dataset == NULL || !reg_add(registry, dataset)) {
        dom_free(dataset);
        return ST_LIMIT;
    }
    snprintf(out, capacity, "OK REGISTER id=%s name=%s group=%s", ident, name, group);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity) {
    StatusCode status = lex_check_allowed(line, UPDATE_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(line, ID_KEY, 1);
    if (status != ST_OK) {
        return status;
    }
    char ident[P218_MAX_ID + 1];
    status = lex_id(lex_get(line, "id"), ident, sizeof(ident));
    if (status != ST_OK) {
        return status;
    }
    Dataset *dataset = reg_find(registry, ident);
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    bool has_add = lex_has(line, "add");
    bool has_index = lex_has(line, "index");
    bool has_value = lex_has(line, "value");
    if (has_add && !has_index && !has_value) {
        bool missing = false;
        int64_t value = 0;
        status = lex_value(lex_get(line, "add"), &missing, &value);
        if (status != ST_OK) {
            return status;
        }
        if (dataset->count >= P218_MAX_SAMPLES) {
            return ST_LIMIT;
        }
        status = jrn_record(journal, "UPDATE", registry);
        if (status != ST_OK) {
            return status;
        }
        dom_append(dataset, missing, value);
    } else if (has_index && has_value && !has_add) {
        int64_t index = 0;
        status = lex_int(lex_get(line, "index"), "index", 1, P218_MAX_SAMPLES, &index);
        if (status != ST_OK) {
            return status;
        }
        bool missing = false;
        int64_t value = 0;
        status = lex_value(lex_get(line, "value"), &missing, &value);
        if (status != ST_OK) {
            return status;
        }
        if (index > (int64_t)dataset->count) {
            return ST_NOT_FOUND;
        }
        status = jrn_record(journal, "UPDATE", registry);
        if (status != ST_OK) {
            return status;
        }
        dom_replace(dataset, index, missing, value);
    } else {
        return ST_BAD_ARG;
    }
    snprintf(out, capacity, "OK UPDATE id=%s count=%d present=%d",
        ident, dataset->count, dom_present_count(dataset));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity) {
    StatusCode status = lex_check_allowed(line, REMOVE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(line, ID_KEY, 1);
    if (status != ST_OK) {
        return status;
    }
    char ident[P218_MAX_ID + 1];
    status = lex_id(lex_get(line, "id"), ident, sizeof(ident));
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, ident) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(journal, "REMOVE", registry);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(registry, ident);
    snprintf(out, capacity, "OK REMOVE id=%s", ident);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity) {
    StatusCode status = lex_check_allowed(line, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(line, STEPS_KEY, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_int(lex_get(line, "steps"), "steps", 1, 2500, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_undo(journal, steps, registry);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity, "OK ROLLBACK steps=%" PRId64 " restored=%" PRId64, steps, steps);
    return ST_OK;
}
