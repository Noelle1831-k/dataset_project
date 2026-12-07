#include "common.h"

static const char *const update_keys[] = {
    "field", "difficulty", "depth", "title"
};

StatusCode ops_register(Registry *registry, Journal *journal,
                        const TokenList *tokens, Concept *out, const char **err) {
    if (tokens->count != 6) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    Concept concept;
    if (dom_make_concept(tokens->items[1], tokens->items[2], tokens->items[3],
                         tokens->items[4], tokens->items[5],
                         reg_next_seq(registry), &concept, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_add(registry, &concept, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (jrn_record(journal, JRN_REGISTER, concept.concept_id, NULL, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = concept;
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal,
                      const TokenList *tokens, Concept *out, const char **err) {
    if (tokens->count < 3) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    char concept_id[32];
    if (dom_normalize_id(tokens->items[1], concept_id, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    Concept current;
    if (reg_get(registry, concept_id, &current, err) != ST_OK) {
        return ST_NOT_FOUND;
    }
    PairList pairs;
    if (lex_parse_pairs(tokens, 2, update_keys, 4, &pairs, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (pairs.count == 0) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    Concept updated;
    if (dom_with_updates(&current, &pairs, &updated, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_put(registry, &updated, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (jrn_record(journal, JRN_UPDATE, concept_id, &current, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = updated;
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal,
                      const TokenList *tokens, Concept *out, const char **err) {
    if (tokens->count != 2) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    char concept_id[32];
    if (dom_normalize_id(tokens->items[1], concept_id, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    Concept removed;
    if (reg_remove(registry, concept_id, &removed, err) != ST_OK) {
        return ST_NOT_FOUND;
    }
    if (jrn_record(journal, JRN_REMOVE, concept_id, &removed, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = removed;
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const TokenList *tokens, int64_t *reverted, const char **err) {
    if (tokens->count != 2) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    int64_t count = 0;
    if (lex_parse_int(tokens->items[1], &count) != ST_OK ||
        count <= 0 || count > 100000) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (jrn_empty(journal)) {
        lex_set_error(err, "EMPTY");
        return ST_EMPTY;
    }
    if (count > jrn_size(journal)) {
        lex_set_error(err, "RANGE");
        return ST_BAD_ARG;
    }
    int64_t done = 0;
    while (done < count) {
        JournalEntry entry;
        if (!jrn_pop(journal, &entry)) {
            break;
        }
        if (entry.has_before) {
            reg_put(registry, &entry.before, err);
        } else {
            Concept discarded;
            reg_remove(registry, entry.concept_id, &discarded, err);
        }
        done += 1;
    }
    *reverted = done;
    return ST_OK;
}
