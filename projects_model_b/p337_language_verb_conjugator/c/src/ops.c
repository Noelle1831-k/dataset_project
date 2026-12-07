#include "common.h"

void out_line(Output *out, const char *line) {
    if (out->count >= OUT_MAX_LINES) return;
    snprintf(out->lines[out->count], OUT_LINE_LEN, "%s", line);
    out->count++;
}

void out_error(Output *out, StatusCode status) {
    out->count = 0;
    snprintf(out->lines[0], OUT_LINE_LEN, "ERR %s", lex_status(status));
    out->count = 1;
}

static bool valid_tense(const char *tense) {
    return strcmp(tense, "PRESENT") == 0 || strcmp(tense, "PAST") == 0;
}

void ops_create(Registry *reg, Journal *journal, const Parsed *input, Output *out) {
    static const char *const keys[] = {"id", "verb", "lang", "group", "stem", "irregular"};
    if (lex_require(input, keys, 6) != ST_OK) return out_error(out, ST_BAD_ARG);
    const char *ident = lex_value(input, "id");
    const char *lemma = lex_value(input, "verb");
    const char *lang = lex_value(input, "lang");
    const char *group = lex_value(input, "group");
    const char *stem = lex_value(input, "stem");
    int irregular = 0;
    if (!lex_valid_id(ident) || !lex_valid_word(lemma, 2) ||
        !lex_valid_word(stem, 1) || !dom_group_valid(lang, group) ||
        lex_int(input, "irregular", 0, 1, &irregular) != ST_OK) {
        return out_error(out, ST_BAD_ARG);
    }
    if (reg_find(reg, ident) != NULL) return out_error(out, ST_DUPLICATE);
    Verb verb;
    dom_make_verb(&verb, ident, lemma, lang, group, stem, irregular);
    RegistrySnapshot snap = reg_snapshot(reg);
    if (!reg_add(reg, &verb)) {
        reg_snapshot_clear(&snap);
        return out_error(out, ST_DUPLICATE);
    }
    jrn_record(journal, "REGISTER", &snap);
    snprintf(out->lines[0], OUT_LINE_LEN, "OK REGISTER id=%s", ident);
    out->count = 1;
}

void ops_conjugate(Registry *reg, Journal *journal, const Parsed *input, Output *out) {
    static const char *const keys[] = {"id", "tense", "person"};
    if (lex_require(input, keys, 3) != ST_OK) return out_error(out, ST_BAD_ARG);
    const char *ident = lex_value(input, "id");
    const char *tense = lex_value(input, "tense");
    int person = 0;
    if (!lex_valid_id(ident) || !valid_tense(tense) ||
        lex_int(input, "person", 1, 6, &person) != ST_OK) {
        return out_error(out, ST_BAD_ARG);
    }
    Verb *verb = reg_find(reg, ident);
    if (verb == NULL) return out_error(out, ST_NOT_FOUND);
    char form[OUT_LINE_LEN];
    if (!dom_conjugate(verb, tense, person, form, sizeof(form))) {
        return out_error(out, ST_BAD_ARG);
    }
    RegistrySnapshot snap = reg_snapshot(reg);
    verb->score += dom_gain(person, verb->irregular);
    verb->drills++;
    jrn_record(journal, "CONJUGATE", &snap);
    snprintf(out->lines[0], OUT_LINE_LEN,
             "OK CONJ id=%s form=%s score=%" PRId64 " mastery=%s",
             ident, form, verb->score, dom_mastery(verb->score));
    out->count = 1;
}

void ops_update(Registry *reg, Journal *journal, const Parsed *input, Output *out) {
    static const char *const keys[] = {"id", "field", "value"};
    if (lex_require(input, keys, 3) != ST_OK) return out_error(out, ST_BAD_ARG);
    const char *ident = lex_value(input, "id");
    const char *field = lex_value(input, "field");
    const char *value = lex_value(input, "value");
    if (strcmp(field, "verb") != 0 && strcmp(field, "lang") != 0 &&
        strcmp(field, "group") != 0 && strcmp(field, "stem") != 0 &&
        strcmp(field, "irregular") != 0) return out_error(out, ST_BAD_ARG);
    Verb *verb = reg_find(reg, ident);
    if (verb == NULL) return out_error(out, ST_NOT_FOUND);
    int int_value = 0;
    if (strcmp(field, "verb") == 0 && !lex_valid_word(value, 2)) return out_error(out, ST_BAD_ARG);
    if (strcmp(field, "stem") == 0 && !lex_valid_word(value, 1)) return out_error(out, ST_BAD_ARG);
    if (strcmp(field, "irregular") == 0 &&
        lex_int(input, "value", 0, 1, &int_value) != ST_OK) return out_error(out, ST_BAD_ARG);
    if (strcmp(field, "lang") == 0 && !dom_group_valid(value, verb->group)) {
        return out_error(out, ST_BAD_ARG);
    }
    if (strcmp(field, "group") == 0 && !dom_group_valid(verb->lang, value)) {
        return out_error(out, ST_BAD_ARG);
    }
    RegistrySnapshot snap = reg_snapshot(reg);
    if (strcmp(field, "verb") == 0) snprintf(verb->lemma, sizeof(verb->lemma), "%s", value);
    else if (strcmp(field, "lang") == 0) snprintf(verb->lang, sizeof(verb->lang), "%s", value);
    else if (strcmp(field, "group") == 0) snprintf(verb->group, sizeof(verb->group), "%s", value);
    else if (strcmp(field, "stem") == 0) snprintf(verb->stem, sizeof(verb->stem), "%s", value);
    else verb->irregular = int_value;
    jrn_record(journal, "UPDATE", &snap);
    snprintf(out->lines[0], OUT_LINE_LEN, "OK UPDATE id=%s", ident);
    out->count = 1;
}

void ops_remove(Registry *reg, Journal *journal, const Parsed *input, Output *out) {
    static const char *const keys[] = {"id"};
    if (lex_require(input, keys, 1) != ST_OK) return out_error(out, ST_BAD_ARG);
    const char *ident = lex_value(input, "id");
    if (!lex_valid_id(ident)) return out_error(out, ST_BAD_ARG);
    if (reg_find(reg, ident) == NULL) return out_error(out, ST_NOT_FOUND);
    RegistrySnapshot snap = reg_snapshot(reg);
    reg_remove(reg, ident);
    jrn_record(journal, "REMOVE", &snap);
    snprintf(out->lines[0], OUT_LINE_LEN, "OK REMOVE id=%s", ident);
    out->count = 1;
}
