#include "common.h"

static const char *const kStatusChoices[] = {"active", "quarantined", "removed"};
static const char *const kKindChoices[] = {"process", "file", "log"};
static const char *const kSortChoices[] = {"risk", "id", "name"};
static const char *const kOrderChoices[] = {"asc", "desc"};

StatusCode srch_parse_filters(const FieldList *fields, SearchSpec *spec,
                              const char **error) {
    const char *status = lex_field(fields, "status");
    const char *kind = lex_field(fields, "kind");
    const char *sort_text = lex_field(fields, "sort");
    const char *order = lex_field(fields, "order");
    const char *limit_text = lex_field(fields, "limit");
    int value = 0;
    spec->has_status = false;
    spec->has_kind = false;
    spec->min_risk = 0;
    spec->max_risk = 100;
    spec->sort_mode = 0;
    spec->descending = true;
    spec->has_limit = false;
    spec->limit = 0;
    if (status != NULL) {
        if (lex_parse_choice(status, kStatusChoices, 3, error) != ST_OK) {
            *error = "BAD_STATUS";
            return ST_BAD_ARG;
        }
        spec->has_status = true;
        strcpy(spec->status, status);
    }
    if (kind != NULL) {
        if (lex_parse_choice(kind, kKindChoices, 3, error) != ST_OK) {
            *error = "BAD_KIND";
            return ST_BAD_ARG;
        }
        spec->has_kind = true;
        strcpy(spec->kind, kind);
    }
    if (lex_field(fields, "min_risk") != NULL) {
        if (lex_parse_integer(lex_field(fields, "min_risk"), 0, 100, &value,
                              error) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->min_risk = value;
    }
    if (lex_field(fields, "max_risk") != NULL) {
        if (lex_parse_integer(lex_field(fields, "max_risk"), 0, 100, &value,
                              error) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->max_risk = value;
    }
    if (spec->min_risk > spec->max_risk) {
        *error = "BAD_RANGE";
        return ST_BAD_ARG;
    }
    if (sort_text != NULL) {
        if (lex_parse_choice(sort_text, kSortChoices, 3, error) != ST_OK) {
            *error = "BAD_SORT";
            return ST_BAD_ARG;
        }
        if (strcmp(sort_text, "risk") == 0) {
            spec->sort_mode = 0;
            spec->descending = true;
        } else if (strcmp(sort_text, "id") == 0) {
            spec->sort_mode = 1;
            spec->descending = false;
        } else {
            spec->sort_mode = 2;
            spec->descending = false;
        }
    }
    if (order != NULL) {
        if (lex_parse_choice(order, kOrderChoices, 2, error) != ST_OK) {
            *error = "BAD_ORDER";
            return ST_BAD_ARG;
        }
        spec->descending = strcmp(order, "desc") == 0;
    }
    if (limit_text != NULL) {
        if (lex_parse_integer(limit_text, 0, 1000, &value, error) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->has_limit = true;
        spec->limit = value;
    }
    return ST_OK;
}

static int srch_compare(const Entity *left, const Entity *right,
                        const SearchSpec *spec) {
    int comparison;
    if (spec->sort_mode == 0) {
        comparison = (left->risk > right->risk) - (left->risk < right->risk);
        if (comparison != 0) {
            return spec->descending ? -comparison : comparison;
        }
        return strcmp(left->id, right->id);
    }
    if (spec->sort_mode == 2) {
        comparison = strcmp(left->name, right->name);
        if (comparison != 0) {
            return spec->descending ? -comparison : comparison;
        }
        return strcmp(left->id, right->id);
    }
    comparison = strcmp(left->id, right->id);
    return spec->descending ? -comparison : comparison;
}

int srch_select(Registry *registry, const SearchSpec *spec, Entity *output,
                int capacity) {
    int count = 0;
    int index;
    for (index = 0; index < registry->count && count < capacity; ++index) {
        Entity *entity = &registry->items[index];
        if (spec->has_status && strcmp(entity->status, spec->status) != 0) {
            continue;
        }
        if (spec->has_kind && strcmp(entity->kind, spec->kind) != 0) {
            continue;
        }
        if (entity->risk < spec->min_risk || entity->risk > spec->max_risk) {
            continue;
        }
        dom_clone_entity(&output[count], entity);
        count += 1;
    }
    for (index = 1; index < count; ++index) {
        Entity key;
        int cursor = index - 1;
        dom_clone_entity(&key, &output[index]);
        while (cursor >= 0 && srch_compare(&output[cursor], &key, spec) > 0) {
            output[cursor + 1] = output[cursor];
            cursor -= 1;
        }
        output[cursor + 1] = key;
    }
    if (spec->has_limit && count > spec->limit) {
        count = spec->limit;
    }
    return count;
}
