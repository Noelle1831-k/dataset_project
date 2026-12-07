#include "common.h"

static const char *const DOM_THEMES[] = {
    "adventure", "culture", "cuisine", "nature", "wellness"
};
static const char *const DOM_STATUSES[] = {"active", "paused"};
static const char *const DOM_REGISTER_FIELDS[] = {
    "id", "name", "theme", "duration", "cost", "region", "slots"
};

static const char *dom_lookup(const FieldMap *values, const char *key) {
    for (int index = 0; index < values->count; index++) {
        if (strcmp(values->items[index].key, key) == 0) {
            return values->items[index].value;
        }
    }
    return NULL;
}

static bool dom_allowed(const char *const *allowed, int n, const char *key) {
    for (int index = 0; index < n; index++) {
        if (strcmp(allowed[index], key) == 0) {
            return true;
        }
    }
    return false;
}

int64_t dom_rating_bp(const Experience *exp) {
    if (exp->rating_count == 0) {
        return 0;
    }
    return (exp->rating_sum * 10000) / exp->rating_count;
}

bool dom_is_active(const Experience *exp) {
    return strcmp(exp->status, "active") == 0;
}

int64_t dom_apply_booking(Experience *exp, int64_t guests) {
    int64_t total = exp->cost * guests;
    exp->slots -= guests;
    exp->revenue += total;
    exp->bookings += 1;
    return total;
}

int64_t dom_add_review(Experience *exp, int64_t rating) {
    exp->rating_sum += rating;
    exp->rating_count += 1;
    return dom_rating_bp(exp);
}

StatusCode dom_build_experience(const FieldMap *values, Experience *out, const char **err) {
    int field_count = (int)(sizeof(DOM_REGISTER_FIELDS) / sizeof(DOM_REGISTER_FIELDS[0]));
    for (int index = 0; index < values->count; index++) {
        if (!dom_allowed(DOM_REGISTER_FIELDS, field_count, values->items[index].key)) {
            *err = "EXTRA_ARG";
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < field_count; index++) {
        if (dom_lookup(values, DOM_REGISTER_FIELDS[index]) == NULL) {
            *err = "BAD_FIELD";
            return ST_BAD_ARG;
        }
    }
    memset(out, 0, sizeof(*out));
    StatusCode status = ST_OK;
    status = lex_parse_word(dom_lookup(values, "id"), 1, 32, LEX_ID_ALPHABET,
                            "BAD_ID", out->ident, sizeof(out->ident), err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_word(dom_lookup(values, "name"), 1, 40, LEX_WORD_ALPHABET,
                            "BAD_FIELD", out->name, sizeof(out->name), err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_word(dom_lookup(values, "region"), 1, 24, LEX_WORD_ALPHABET,
                            "BAD_FIELD", out->region, sizeof(out->region), err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_choice(dom_lookup(values, "theme"), DOM_THEMES, 5,
                              "BAD_THEME", out->theme, sizeof(out->theme), err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_range(dom_lookup(values, "duration"), 1, 100000, &out->duration, err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_range(dom_lookup(values, "cost"), 0, 10000000, &out->cost, err);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_range(dom_lookup(values, "slots"), 0, 10000, &out->slots, err);
    if (status != ST_OK) {
        return status;
    }
    memcpy(out->status, "active", 7);
    return ST_OK;
}

StatusCode dom_validate_update(const char *key, const char *raw, UpdateValue *out, const char **err) {
    memset(out, 0, sizeof(*out));
    if (strcmp(key, "cost") == 0) {
        return lex_parse_range(raw, 0, 10000000, &out->number, err);
    }
    if (strcmp(key, "slots") == 0) {
        return lex_parse_range(raw, 0, 10000, &out->number, err);
    }
    if (strcmp(key, "duration") == 0) {
        return lex_parse_range(raw, 1, 100000, &out->number, err);
    }
    if (strcmp(key, "status") == 0) {
        out->textual = true;
        return lex_parse_choice(raw, DOM_STATUSES, 2, "BAD_STATUS",
                                out->text, sizeof(out->text), err);
    }
    *err = "BAD_FIELD";
    return ST_BAD_ARG;
}
