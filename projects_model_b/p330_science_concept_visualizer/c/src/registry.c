#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->next_seq = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_next_seq(Registry *registry) {
    registry->next_seq += 1;
    return registry->next_seq;
}

const Concept *reg_find(const Registry *registry, const char *concept_id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].concept_id, concept_id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_get(const Registry *registry, const char *concept_id,
                   Concept *out, const char **err) {
    const Concept *found = reg_find(registry, concept_id);
    if (found == NULL) {
        lex_set_error(err, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    *out = *found;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const Concept *concept, const char **err) {
    if (reg_find(registry, concept->concept_id) != NULL) {
        lex_set_error(err, "EXISTS");
        return ST_BAD_ARG;
    }
    if (registry->count >= REG_MAX_CONCEPTS) {
        lex_set_error(err, "RANGE");
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *concept;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const Concept *concept, const char **err) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].concept_id, concept->concept_id) == 0) {
            registry->items[index] = *concept;
            return ST_OK;
        }
    }
    if (registry->count >= REG_MAX_CONCEPTS) {
        lex_set_error(err, "RANGE");
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *concept;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *concept_id,
                      Concept *out, const char **err) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].concept_id, concept_id) == 0) {
            *out = registry->items[index];
            for (int move = index; move + 1 < registry->count; ++move) {
                registry->items[move] = registry->items[move + 1];
            }
            registry->count -= 1;
            return ST_OK;
        }
    }
    lex_set_error(err, "NOT_FOUND");
    return ST_NOT_FOUND;
}

int reg_field_count(const Registry *registry) {
    int fields = 0;
    for (int index = 0; index < registry->count; ++index) {
        bool seen = false;
        for (int earlier = 0; earlier < index; ++earlier) {
            if (strcmp(registry->items[earlier].field_name,
                       registry->items[index].field_name) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            fields += 1;
        }
    }
    return fields;
}
