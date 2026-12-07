#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "modality", "region", "quality"};
static const char *const FIND_KEYS[] = {"id", "type", "size", "confidence"};
static const char *const ID_KEY[] = {"id"};

StatusCode ops_register(const Fields *fields, Registry *registry,
                        Journal *journal, char *line, size_t capacity) {
    if (!lex_fields_only(fields, REGISTER_KEYS, 4, NULL, 0)) {
        return ST_SYNTAX;
    }
    const char *id_text = lex_value(fields, "id");
    const char *modality = lex_value(fields, "modality");
    const char *region = lex_value(fields, "region");
    const char *quality_text = lex_value(fields, "quality");
    char ident[MAX_ID_LEN + 1];
    if (!lex_decode_id(id_text, ident) ||
        !dom_in_list(modality, DOM_MODALITIES, 4) ||
        !dom_in_list(region, DOM_REGIONS, 5)) {
        return ST_BAD_ARG;
    }
    int64_t quality = 0;
    if (!lex_decode_uint(quality_text, &quality)) {
        return ST_BAD_ARG;
    }
    if (quality > 100) {
        return ST_RANGE;
    }
    if (reg_has(registry, ident)) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_STUDIES) {
        return ST_LIMIT;
    }
    (void)jrn_record(journal, registry);
    Study study = dom_make_study(ident, modality, region, quality);
    reg_add(registry, &study);
    snprintf(line, capacity, "OK REGISTER id=%s", ident);
    return ST_OK;
}

StatusCode ops_find(const Fields *fields, Registry *registry, Journal *journal,
                    char *line, size_t capacity) {
    if (!lex_fields_only(fields, FIND_KEYS, 4, NULL, 0)) {
        return ST_SYNTAX;
    }
    char ident[MAX_ID_LEN + 1];
    const char *id_text = lex_value(fields, "id");
    const char *kind = lex_value(fields, "type");
    if (!lex_decode_id(id_text, ident) ||
        !dom_in_list(kind, DOM_TYPES, 5)) {
        return ST_BAD_ARG;
    }
    int64_t size = 0;
    int64_t confidence = 0;
    if (!lex_decode_uint(lex_value(fields, "size"), &size) ||
        !lex_decode_uint(lex_value(fields, "confidence"), &confidence)) {
        return ST_BAD_ARG;
    }
    if (size < 1 || size > 200 || confidence > 10000) {
        return ST_RANGE;
    }
    Study *study = reg_get(registry, ident);
    if (study == NULL) {
        return ST_NOT_FOUND;
    }
    if (study->lesion_count >= MAX_LESIONS) {
        return ST_LIMIT;
    }
    (void)jrn_record(journal, registry);
    Lesion *lesion = &study->lesions[study->lesion_count];
    snprintf(lesion->kind, sizeof(lesion->kind), "%s", kind);
    lesion->size = size;
    lesion->confidence = confidence;
    study->lesion_count++;
    study->analyzed = false;
    int64_t score = dom_score(study);
    snprintf(line, capacity, "OK FIND id=%s lesions=%d score=%" PRId64
             " grade=%s", ident, study->lesion_count, score,
             dom_grade(score));
    return ST_OK;
}

StatusCode ops_analyze(const Fields *fields, Registry *registry,
                       Journal *journal, char *line, size_t capacity) {
    if (!lex_fields_only(fields, ID_KEY, 1, NULL, 0)) {
        return ST_SYNTAX;
    }
    char ident[MAX_ID_LEN + 1];
    if (!lex_decode_id(lex_value(fields, "id"), ident)) {
        return ST_BAD_ARG;
    }
    Study *study = reg_get(registry, ident);
    if (study == NULL) {
        return ST_NOT_FOUND;
    }
    (void)jrn_record(journal, registry);
    study->analyzed = true;
    int64_t score = dom_score(study);
    char alerts[96];
    dom_alerts(study, alerts, sizeof(alerts));
    snprintf(line, capacity, "OK ANALYZE id=%s lesions=%d score=%" PRId64
             " grade=%s alerts=%s", ident, study->lesion_count, score,
             dom_grade(score), alerts);
    return ST_OK;
}

StatusCode ops_remove(const Fields *fields, Registry *registry,
                      Journal *journal, char *line, size_t capacity) {
    if (!lex_fields_only(fields, ID_KEY, 1, NULL, 0)) {
        return ST_SYNTAX;
    }
    char ident[MAX_ID_LEN + 1];
    if (!lex_decode_id(lex_value(fields, "id"), ident)) {
        return ST_BAD_ARG;
    }
    if (!reg_has(registry, ident)) {
        return ST_NOT_FOUND;
    }
    (void)jrn_record(journal, registry);
    reg_remove(registry, ident);
    snprintf(line, capacity, "OK REMOVE id=%s remaining=%zu", ident,
             reg_count(registry));
    return ST_OK;
}
