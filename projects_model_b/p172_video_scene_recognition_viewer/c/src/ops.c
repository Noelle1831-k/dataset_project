#include "common.h"

static void fail(OpResult *result, StatusCode status) {
    result->ok = false;
    snprintf(result->line, sizeof(result->line), "%s", dom_status_error(status));
}

static bool apply_register(Registry *registry, JournalLog *journal, const FieldMap *fields,
                           OpResult *result) {
    const char *allowed[] = {"id", "start", "end", "score", "label"};
    if (!lex_exact_fields(fields, allowed, 5)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    if (!lex_valid_ident(fm_get(fields, "id", ""), ID_LIMIT) ||
        !lex_valid_ident(fm_get(fields, "label", ""), LABEL_LIMIT)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    int64_t start = 0;
    int64_t end = 0;
    int64_t score = 0;
    if (!lex_parse_bounded(fm_get(fields, "start", ""), 0, 1000000000LL, &start) ||
        !lex_parse_bounded(fm_get(fields, "end", ""), 0, 1000000000LL, &end) ||
        !lex_parse_bounded(fm_get(fields, "score", ""), 0, 10000, &score)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    Scene scene;
    dom_build_scene(&scene, fm_get(fields, "id", ""), start, end, score,
                    fm_get(fields, "label", ""));
    if (dom_validate_scene(&scene) != ST_OK) {
        fail(result, ST_RANGE);
        return false;
    }
    if (reg_find(registry, scene.ident) != NULL) {
        fail(result, ST_DUPLICATE);
        return false;
    }
    jrn_record(journal, "REGISTER", registry);
    reg_add(registry, &scene);
    result->ok = true;
    met_format_scene(result->line, sizeof(result->line), "OK REGISTER", &scene);
    return true;
}

static bool apply_update(Registry *registry, JournalLog *journal, const FieldMap *fields,
                         OpResult *result) {
    const char *allowed[] = {"id", "start", "end", "score", "label"};
    if (!lex_only_fields(fields, allowed, 5) || !fm_has(fields, "id") || fields->count == 1) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    if (!lex_valid_ident(fm_get(fields, "id", ""), ID_LIMIT)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    Scene *found = reg_find(registry, fm_get(fields, "id", ""));
    if (found == NULL) {
        fail(result, ST_NOT_FOUND);
        return false;
    }
    Scene old = *found;
    int64_t start = old.start;
    int64_t end = old.end;
    int64_t score = old.score;
    const char *label = old.label;
    if (fm_has(fields, "start") &&
        !lex_parse_bounded(fm_get(fields, "start", ""), 0, 1000000000LL, &start)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    if (fm_has(fields, "end") &&
        !lex_parse_bounded(fm_get(fields, "end", ""), 0, 1000000000LL, &end)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    if (fm_has(fields, "score") &&
        !lex_parse_bounded(fm_get(fields, "score", ""), 0, 10000, &score)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    if (fm_has(fields, "label")) {
        label = fm_get(fields, "label", "");
    }
    if (!lex_valid_ident(label, LABEL_LIMIT)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    Scene scene;
    dom_build_scene(&scene, old.ident, start, end, score, label);
    if (dom_validate_scene(&scene) != ST_OK) {
        fail(result, ST_RANGE);
        return false;
    }
    jrn_record(journal, "UPDATE", registry);
    reg_replace(registry, &scene);
    result->ok = true;
    met_format_scene(result->line, sizeof(result->line), "OK UPDATE", &scene);
    return true;
}

static bool apply_remove(Registry *registry, JournalLog *journal, const FieldMap *fields,
                         OpResult *result) {
    const char *allowed[] = {"id"};
    if (!lex_exact_fields(fields, allowed, 1) ||
        !lex_valid_ident(fm_get(fields, "id", ""), ID_LIMIT)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    const char *ident = fm_get(fields, "id", "");
    if (reg_find(registry, ident) == NULL) {
        fail(result, ST_NOT_FOUND);
        return false;
    }
    jrn_record(journal, "REMOVE", registry);
    reg_remove(registry, ident);
    result->ok = true;
    snprintf(result->line, sizeof(result->line), "OK REMOVE id=%s", ident);
    return true;
}

static bool apply_rollback(Registry *registry, JournalLog *journal, const FieldMap *fields,
                           OpResult *result) {
    const char *allowed[] = {"n"};
    int64_t steps = 0;
    if (!lex_exact_fields(fields, allowed, 1) ||
        !lex_parse_bounded(fm_get(fields, "n", ""), 0, 1000000, &steps)) {
        fail(result, ST_BAD_ARG);
        return false;
    }
    int applied = jrn_rewind(journal, registry, steps);
    result->ok = true;
    snprintf(result->line, sizeof(result->line), "OK ROLLBACK applied=%d history=%zu",
             applied, jrn_depth(journal));
    return true;
}

bool ops_handle(Registry *registry, JournalLog *journal, const char *command,
                const FieldMap *fields, OpResult *result) {
    if (!fields->syntax_ok) {
        fail(result, ST_SYNTAX);
        return false;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return apply_register(registry, journal, fields, result);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return apply_update(registry, journal, fields, result);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return apply_remove(registry, journal, fields, result);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return apply_rollback(registry, journal, fields, result);
    }
    fail(result, ST_COMMAND);
    return false;
}
