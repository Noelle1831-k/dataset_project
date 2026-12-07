#include "common.h"

static bool valid_text_token(const char *raw, size_t maximum) {
    size_t length = strlen(raw);
    if (length == 0 || length > maximum) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)raw[index];
        bool first = index == 0;
        if (first && !isalnum(ch)) {
            return false;
        }
        if (!first && !isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_normalize_id(const char *raw, char *out, const char **err) {
    if (!valid_text_token(raw, 16)) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    lex_upper_copy(raw, out, 32);
    return ST_OK;
}

StatusCode dom_normalize_title(const char *raw, char *out, const char **err) {
    if (!valid_text_token(raw, 32)) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode dom_normalize_field(const char *raw, char *out, const char **err) {
    static const char *fields[] = {
        "PHYSICS", "CHEMISTRY", "BIOLOGY", "ASTRONOMY", "ECOLOGY", "NEUROSCIENCE"
    };
    char candidate[16];
    lex_upper_copy(raw, candidate, sizeof(candidate));
    for (size_t index = 0; index < sizeof(fields) / sizeof(fields[0]); ++index) {
        if (strcmp(candidate, fields[index]) == 0) {
            strcpy(out, candidate);
            return ST_OK;
        }
    }
    lex_set_error(err, "FIELD");
    return ST_BAD_ARG;
}

static StatusCode decode_canonical(const char *raw, int64_t lower, int64_t upper,
                                   int64_t *out, const char **err) {
    int64_t value = 0;
    if (raw[0] < '1' || raw[0] > '9' ||
        lex_parse_int(raw, &value) != ST_OK || value < lower || value > upper) {
        lex_set_error(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode dom_decode_difficulty(const char *raw, int64_t *out, const char **err) {
    return decode_canonical(raw, 1, 100, out, err);
}

StatusCode dom_decode_depth(const char *raw, int64_t *out, const char **err) {
    return decode_canonical(raw, 1, 8, out, err);
}

StatusCode dom_make_concept(const char *raw_id, const char *raw_field,
                            const char *raw_difficulty, const char *raw_depth,
                            const char *raw_title, int64_t seq,
                            Concept *out, const char **err) {
    Concept concept;
    memset(&concept, 0, sizeof(concept));
    if (dom_normalize_id(raw_id, concept.concept_id, err) != ST_OK ||
        dom_normalize_field(raw_field, concept.field_name, err) != ST_OK ||
        dom_decode_difficulty(raw_difficulty, &concept.difficulty, err) != ST_OK ||
        dom_decode_depth(raw_depth, &concept.depth, err) != ST_OK ||
        dom_normalize_title(raw_title, concept.title, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    concept.seq = seq;
    *out = concept;
    return ST_OK;
}

StatusCode dom_with_updates(const Concept *concept, const PairList *pairs,
                            Concept *out, const char **err) {
    Concept updated = *concept;
    if (pairs->count == 0) {
        lex_set_error(err, "ARGS");
        return ST_BAD_ARG;
    }
    const char *value = lex_pair_value(pairs, "field");
    if (value != NULL && dom_normalize_field(value, updated.field_name, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_pair_value(pairs, "difficulty");
    if (value != NULL && dom_decode_difficulty(value, &updated.difficulty, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_pair_value(pairs, "depth");
    if (value != NULL && dom_decode_depth(value, &updated.depth, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_pair_value(pairs, "title");
    if (value != NULL && dom_normalize_title(value, updated.title, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = updated;
    return ST_OK;
}

int64_t dom_score(const Concept *concept) {
    return 150 + concept->depth * 30 + (100 - concept->difficulty) * 2;
}
