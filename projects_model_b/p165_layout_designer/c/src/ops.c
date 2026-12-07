#include "common.h"

static StatusCode commit(Ops *ops, const char *label) {
    return jrn_record(ops->journal, label, ops->registry);
}

StatusCode ops_register(Ops *ops, const Fields *fields, char *out, size_t cap) {
    Element element;
    if (dom_build(fields, &element) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_contains(ops->registry, element.eid)) {
        return ST_ID_EXISTS;
    }
    if (commit(ops, "register") != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_add(ops->registry, &element) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(out, cap, "OK REGISTER id=%s", element.eid);
    return ST_OK;
}

StatusCode ops_update(Ops *ops, const Fields *fields, char *out, size_t cap) {
    char eid[ID_MAX + 1];
    Element *current;
    Element updated;
    if (!fld_has(fields, "id") || lex_parse_id(fld_get(fields, "id"), eid) != ST_OK) {
        return ST_BAD_ARG;
    }
    current = reg_get(ops->registry, eid);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_update(current, fields, &updated) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (commit(ops, "update") != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_add(ops->registry, &updated) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(out, cap, "OK UPDATE id=%s", eid);
    return ST_OK;
}

StatusCode ops_remove(Ops *ops, const Fields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id"};
    char eid[ID_MAX + 1];
    if (lex_check_keys(fields, required, 1, NULL, 0) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_parse_id(fld_get(fields, "id"), eid) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!reg_contains(ops->registry, eid)) {
        return ST_NOT_FOUND;
    }
    if (commit(ops, "remove") != ST_OK) {
        return ST_BAD_ARG;
    }
    reg_remove(ops->registry, eid);
    snprintf(out, cap, "OK REMOVE id=%s", eid);
    return ST_OK;
}

StatusCode ops_align(Ops *ops, const Fields *fields, char *out, size_t cap) {
    static const char *const required[] = {"target", "axis", "mode"};
    const char *axis = fld_get(fields, "axis");
    const char *mode = fld_get(fields, "mode");
    const char *target_raw = fld_get(fields, "target");
    ElementList selected = {NULL, 0};
    size_t keep = 0;
    size_t index;
    int scope;
    char operand[ID_MAX + 1];
    i64 value = 0;
    if (lex_check_keys(fields, required, 3, NULL, 0) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (axis == NULL || mode == NULL || target_raw == NULL) {
        return ST_BAD_ARG;
    }
    if (strcmp(axis, "left") != 0 && strcmp(axis, "right") != 0 &&
        strcmp(axis, "top") != 0 && strcmp(axis, "bottom") != 0) {
        return ST_BAD_ARG;
    }
    if (strcmp(mode, "min") != 0 && strcmp(mode, "max") != 0 && strcmp(mode, "mean") != 0) {
        return ST_BAD_ARG;
    }
    if (lex_parse_target(target_raw, &scope, operand) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (scope == 2) {
        Element *item = reg_get(ops->registry, operand);
        if (item == NULL) {
            return ST_EMPTY;
        }
        selected.items = (Element *)malloc(sizeof(Element));
        if (selected.items == NULL) {
            return ST_BAD_ARG;
        }
        selected.items[0] = *item;
        selected.count = 1;
    } else {
        if (reg_all(ops->registry, &selected) != ST_OK) {
            return ST_BAD_ARG;
        }
        for (index = 0; index < selected.count; ++index) {
            if (scope == 1 && strcmp(selected.items[index].kind, operand) != 0) {
                continue;
            }
            selected.items[keep] = selected.items[index];
            keep += 1;
        }
        selected.count = keep;
    }
    if (selected.count == 0) {
        list_free(&selected);
        return ST_EMPTY;
    }
    if (strcmp(mode, "mean") == 0) {
        i64 total = 0;
        for (index = 0; index < selected.count; ++index) {
            if (strcmp(axis, "left") == 0) total += selected.items[index].x;
            else if (strcmp(axis, "right") == 0) total += dom_right(&selected.items[index]);
            else if (strcmp(axis, "top") == 0) total += selected.items[index].y;
            else total += dom_bottom(&selected.items[index]);
        }
        value = total / (i64)selected.count;
    } else {
        for (index = 0; index < selected.count; ++index) {
            i64 edge;
            if (strcmp(axis, "left") == 0) edge = selected.items[index].x;
            else if (strcmp(axis, "right") == 0) edge = dom_right(&selected.items[index]);
            else if (strcmp(axis, "top") == 0) edge = selected.items[index].y;
            else edge = dom_bottom(&selected.items[index]);
            if (index == 0 || (strcmp(mode, "min") == 0 && edge < value) ||
                (strcmp(mode, "max") == 0 && edge > value)) {
                value = edge;
            }
        }
    }
    for (index = 0; index < selected.count; ++index) {
        Element *item = &selected.items[index];
        if (strcmp(axis, "left") == 0) item->x = value;
        else if (strcmp(axis, "right") == 0) item->x = value - item->w;
        else if (strcmp(axis, "top") == 0) item->y = value;
        else item->y = value - item->h;
        if (item->x < 0 || item->x > 9999 || item->y < 0 || item->y > 9999) {
            list_free(&selected);
            return ST_RANGE;
        }
    }
    if (commit(ops, "align") != ST_OK) {
        list_free(&selected);
        return ST_BAD_ARG;
    }
    for (index = 0; index < selected.count; ++index) {
        if (reg_add(ops->registry, &selected.items[index]) != ST_OK) {
            list_free(&selected);
            return ST_BAD_ARG;
        }
    }
    snprintf(out, cap, "OK ALIGN target=%s axis=%s mode=%s moved=%zu value=%" PRId64,
             target_raw, axis, mode, selected.count, value);
    list_free(&selected);
    return ST_OK;
}

StatusCode ops_rollback(Ops *ops, const Fields *fields, char *out, size_t cap) {
    static const char *const required[] = {"steps"};
    i64 steps;
    int depth;
    if (lex_check_keys(fields, required, 1, NULL, 0) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_parse_int(fld_get(fields, "steps"), &steps) != ST_OK || steps < 1) {
        return ST_BAD_ARG;
    }
    depth = jrn_rollback(ops->journal, steps, ops->registry);
    if (depth < 1) {
        return ST_RANGE;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " count=%d", steps, depth);
    return ST_OK;
}
